{
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { nixpkgs, ... }:
    let
      system = "x86_64-linux";
      pkgs = nixpkgs.legacyPackages.${system};
      llvm = pkgs.llvmPackages_latest;
    in {
      devShells.${system}.default =
        pkgs.mkShell.override { stdenv = pkgs.gcc16Stdenv; } {
          packages = [
            llvm.clang-tools   # clangd, clang-format, clang-tidy
            pkgs.cmake
            pkgs.ninja
          ];

          CMAKE_GENERATOR = "Ninja";
          CMAKE_EXPORT_COMPILE_COMMANDS = "ON";
        };
    };
}
