{
  "targets": [
    {
      "target_name": "IrSdkNodeBindings",
      "cflags": [
        "-Wall",
        "-std=c++17"
      ],

      "sources": [
        "src/cpp/IrSdkNodeBindings.cpp",
        "src/cpp/IrSdkCommand.cpp",
        "src/cpp/IRSDKWrapper.cpp",
        "src/cpp/IrSdkBindingHelpers.cpp",
        "src/cpp/platform/platform.cpp"
      ],
      "dependencies": [
        "<!(node -p \"require('node-addon-api').targets\"):node_addon_api_except_all"
      ],
      "defines": ["NAPI_VERSION=9"],
      "default_configuration": "Release",
      "conditions": [
        ["OS=='linux'", {
          "libraries": [
            "-lrt",
            "-lpthread"
          ],
          "cflags": [
            "-D_POSIX_C_SOURCE=199309L"
          ]
        }]
      ]
    }
  ]
}
