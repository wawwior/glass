{
  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs";
    flake-parts = {
      url = "github:hercules-ci/flake-parts";
      inputs.nixpkgs-lib.follows = "nixpkgs";
    };
  };

  outputs =
    inputs:
    inputs.flake-parts.lib.mkFlake { inherit inputs; } (
      { ... }: {
        systems = [
          "x86_64-linux"
        ];

        perSystem = { pkgs, ... }: {
          devShells.default = pkgs.mkShell {

            nativeBuildInputs = with pkgs; [
              gcc
              shaderc
              gnumake

              clang-tools
              bear
              glsl_analyzer
            ];

            buildInputs = with pkgs; [
              glfw
              glm

              vulkan-headers
              vulkan-loader
              vulkan-validation-layers

              # libx11
              # libxcursor
              # libxi
              # libxrandr

            ];

            VK_LAYER_PATH = "${pkgs.vulkan-validation-layers}/share/vulkan/explicit_layer.d";
          };
        };
      }
    );
}
