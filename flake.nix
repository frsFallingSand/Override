{
  description = "VEX V5 PROS development environment (Project-isolated nvim + clangd)";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  };

  outputs =
    { self, nixpkgs }:
    let
      supportedSystems = [
        "x86_64-linux"
        "aarch64-linux"
      ];
      forAllSystems = nixpkgs.lib.genAttrs supportedSystems;
    in
    {
      devShells = forAllSystems (
        system:
        let
          pkgs = import nixpkgs { inherit system; };
          llvm = pkgs.llvmPackages;
          python = pkgs.python312;
          # 使用 GCC 13（严格 < 14.3），避免 unstable 默认 GCC 15.x 引发 PROS 链接/运行异常
          armToolchain = pkgs.gcc-arm-embedded-14;

          # 1. arm-none-eabi 专用 clangd 包装器
          clangd-arm = pkgs.writeShellScriptBin "clangd" ''
            unset CPATH CPLUS_INCLUDE_PATH C_INCLUDE_PATH
            qd="${armToolchain}/bin/arm-none-eabi-*,**/arm-none-eabi-*"
            args=()
            has_qd=0
            prev_is_qd=0

            for arg in "$@"; do
              if [ "$prev_is_qd" -eq 1 ]; then
                if [ -n "$arg" ]; then
                  args+=("''${arg},''${qd}")
                else
                  args+=("''${qd}")
                fi
                prev_is_qd=0
                has_qd=1
                continue
              fi

              case "$arg" in
                --query-driver=*|-query-driver=*)
                  val="''${arg#*=}"
                  if [ -n "$val" ]; then
                    args+=("--query-driver=''${val},''${qd}")
                  else
                    args+=("--query-driver=''${qd}")
                  fi
                  has_qd=1
                  ;;
                --query-driver|-query-driver)
                  args+=("--query-driver")
                  prev_is_qd=1
                  ;;
                *)
                  args+=("$arg")
                  ;;
              esac
            done

            if [ "$has_qd" -eq 0 ]; then
              args+=("--query-driver=''${qd}")
            fi

            exec ${llvm.clang-unwrapped}/bin/clangd \
              --resource-dir="${llvm.clang}/resource-root" \
              "''${args[@]}"
          '';

          # 2. 保留 clang-format 等工具，剔除默认 clangd
          clang-tools-extra = pkgs.runCommand "clang-tools-no-clangd" { } ''
            mkdir -p $out/bin
            for bin in ${llvm.clang-tools}/bin/*; do
              name=$(basename "$bin")
              if [ "$name" != "clangd" ]; then
                ln -s "$bin" "$out/bin/$name"
              fi
            done
          '';

          # 3. 仅在本项目内拦截 clangd 的 Lua 预加载脚本（不修改 ~/.config/nvim）
          preloadLua = pkgs.writeText "pros-nvim-preload.lua" ''
            local nix_clangd_dir = "${clangd-arm}/bin"
            local nix_tools_dir = "${clang-tools-extra}/bin"
            local nix_clangd = nix_clangd_dir .. "/clangd"

            local function prepend_dir(dir)
              local path = vim.env.PATH or ""
              if not vim.startswith(path, dir .. ":") then
                vim.env.PATH = dir .. ":" .. path
              end
            end

            local function ensure_nix_path()
              prepend_dir(nix_tools_dir)
              prepend_dir(nix_clangd_dir)
            end

            local function patch_clangd_config(config)
              if type(config) ~= "table" or config.name ~= "clangd" then
                return config
              end
              ensure_nix_path()
              local patched = vim.tbl_extend("force", {}, config)
              if type(patched.cmd) == "table" and type(patched.cmd[1]) == "string" then
                if patched.cmd[1] == "clangd" or patched.cmd[1]:match("[/\\]clangd$") then
                  local new_cmd = { nix_clangd }
                  for i = 2, #patched.cmd do
                    new_cmd[i] = patched.cmd[i]
                  end
                  patched.cmd = new_cmd
                end
              end
              return patched
            end

            -- 兼容 Neovim 0.11/0.12 (vim.lsp.start) 与 0.10 (vim.lsp.start_client)
            local ok, lsp = pcall(function() return vim.lsp end)
            if ok and lsp then
              if lsp.start then
                local orig_start = lsp.start
                lsp.start = function(config, opts)
                  return orig_start(patch_clangd_config(config), opts)
                end
              end
              if lsp.start_client then
                local orig_start_client = lsp.start_client
                lsp.start_client = function(config)
                  return orig_start_client(patch_clangd_config(config))
                end
              end
            end

            -- 即使 Mason 修改了 PATH，打开 C/C++ 文件后也把 Nix 工具放回最前
            vim.api.nvim_create_autocmd({ "FileType", "User" }, {
              pattern = { "c", "cpp", "objc", "objcpp", "VeryLazy" },
              callback = ensure_nix_path,
            })
          '';

          # 4. 本项目专用的 nvim 包装器：
          #    优先复用你系统原有的 nvim（保持版本与 extraPackages 完全一致），
          #    若当前 PATH 里找不到则自动回退到 pkgs.neovim-unwrapped
          nvim-pros = pkgs.writeShellScriptBin "nvim" ''
            self_real="$(readlink -f "$0")"
            real_nvim=""
            old_ifs="$IFS"
            IFS=':'
            for d in $PATH; do
              [ -z "$d" ] && continue
              if [ -x "$d/nvim" ] && [ "$(readlink -f "$d/nvim")" != "$self_real" ]; then
                real_nvim="$d/nvim"
                break
              fi
            done
            IFS="$old_ifs"

            if [ -z "$real_nvim" ]; then
              real_nvim="${pkgs.neovim-unwrapped}/bin/nvim"
            fi

            exec "$real_nvim" --cmd "luafile ${preloadLua}" "$@"
          '';
        in
        {
          default = pkgs.mkShell {
            packages = with pkgs; [
              armToolchain
              gnumake
              bear
              clangd-arm
              clang-tools-extra
              nvim-pros
              python
              uv
            ];

            shellHook = ''
              export UV_PYTHON="${python}/bin/python"
              export UV_PYTHON_DOWNLOADS="never"

              PROS_VENV="''${XDG_DATA_HOME:-$HOME/.local/share}/pros-nix-venv"

              if [ ! -x "$PROS_VENV/bin/pros" ] || ! "$PROS_VENV/bin/python" -c "import pkg_resources, sentry_sdk, pros.cli.main" 2>/dev/null; then
                echo "[PROS] 正在初始化 pros-cli 环境 ($PROS_VENV)..."
                uv venv --clear "$PROS_VENV" --python "${python}/bin/python"
                if [ -d "$PWD/pros-wheels" ]; then
                  uv pip install --offline --no-index --find-links "$PWD/pros-wheels" \
                    --python "$PROS_VENV/bin/python" \
                    "pros-cli" "setuptools<81" "sentry-sdk<2" || echo "[PROS] 离线安装失败"
                else
                  uv pip install --python "$PROS_VENV/bin/python" \
                    "pros-cli" "setuptools<81" "sentry-sdk<2" || echo "[PROS] 警告：pros-cli 安装失败，请检查网络"
                fi
              fi

              export PATH="$PROS_VENV/bin:$PATH"

              if [ -f "$PWD/project.pros" ] && [ ! -s "$PWD/compile_commands.json" ]; then
                echo "[PROS] 提示：未检测到 compile_commands.json，请运行: pros make clean && bear -- pros make all"
              fi
            '';
          };
        }
      );
    };
}
