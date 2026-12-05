{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  name = "veil-dev";

  packages = with pkgs; [
    # C++ compiler
    gcc

    # Build system
    cmake
    ninja
    gnumake
    pkg-config

    # Editor
    neovim

    # Version control
    git

    # Database
    sqlite

    # Cryptography
    openssl
    libsodium

    # Code analysis
    clang-tools
    cppcheck

    # Testing
    catch2_3

    # Documentation
    doxygen
    graphviz

    # File structure
    tree
  ];

  shellHook = ''
    echo "================================"
    echo "          VEIL DEV"
    echo "================================"
    echo "C++:     $(g++ --version | head -n 1)"
    echo "CMake:   $(cmake --version | head -n 1)"
    echo "Ninja:   $(ninja --version)"
    echo "Neovim:  $(nvim --version | head -n 1)"
    echo "================================"
    echo "Welcome to Veil development."
  '';
}