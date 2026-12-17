{ pkgs ? import <nixpkgs> { } }:
pkgs.mkShell {
  packages = with pkgs; [
    gcc gnumake gcc-arm-embedded openocd stlink fontconfig
    (python3.withPackages (ps: with ps; [ numpy pillow pyserial tkinter ]))
  ];
  # nix's compiler wrapper adds hardening flags that fight -O0 debug / sanitizers
  hardeningDisable = [ "all" ];
}
