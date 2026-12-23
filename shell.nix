# Toolchain for building Keyball firmware against QMK 0.22.14
{ pkgs ? import <nixpkgs> { } }:
pkgs.mkShellNoCC {
  packages = [
    pkgs.gnumake
    pkgs.gcc
    pkgs.pkgsCross.avr.buildPackages.gcc
    pkgs.pkgsCross.avr.buildPackages.binutils
    pkgs.gcc-arm-embedded
    pkgs.avrdude
    pkgs.qmk
    (pkgs.python3.withPackages (p: with p; [
      appdirs argcomplete colorama dotty-dict hid hjson jsonschema
      milc pygments pyserial pyusb pillow setuptools
    ]))
  ];
}
