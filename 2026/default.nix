let
  sources = import ./npins;
  pkgs = import sources.nixpkgs { };
in
pkgs.stdenv.mkDerivation {
  name = "advent2026";
  src = ./.;

  buildInputs = [
    pkgs.cmake
    pkgs.ninja
  ];
}
