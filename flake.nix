{
  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs =
    {
      self,
      nixpkgs,
      flake-utils,
    }:
    flake-utils.lib.eachDefaultSystem (
      system:
      let
        pkgs = nixpkgs.legacyPackages.${system};

        projectName = "amg";

        devPackages = with pkgs; [
          clang-tools
          gersemi

          gdb
          llvm # llvm-ar/llvm-ranlib, needed by CMake for clang LTO
          llvmPackages.openmp

          ccache
          cmake
          ninja
          pkg-config

          eigen
        ];

        shellEnv = {
          CMAKE_CXX_COMPILER_LAUNCHER = "ccache";
          CMAKE_GENERATOR = "Ninja";
        };
      in
      {
        packages = rec {
          default = pkgs.clangStdenv.mkDerivation {
            pname = projectName;
            version = "0.1.0";
            src = ./.;

            nativeBuildInputs = with pkgs; [
              cmake
              ninja
              pkg-config
            ];

            buildInputs = with pkgs; [
              llvmPackages.openmp
              eigen
              stb
            ];
          };
        };

        devShells = rec {
          default = gcc;
          clang = pkgs.mkShell.override { stdenv = pkgs.clangStdenv; } {
            packages = devPackages;
            env = shellEnv;
          };
          gcc = pkgs.mkShell.override { stdenv = pkgs.gccStdenv; } {
            packages = devPackages;
            env = shellEnv;
          };
        };
      }
    );
}
