{
  "targets": [
    {
      "target_name": "streamx",
      "sources": [
        "src/streamx.cpp",
        "src/StreamServer.cpp",
        "src/StreamClient.cpp"
      ],
      "include_dirs": [
        "<!@(node -p \"require('node-addon-api').include\")",
        "src"
      ],
      "conditions": [
        ["OS=='mac'", {
          "include_dirs": [
            "<!@(brew --prefix boost)/include"
          ]
        }]
      ],
      "defines": ["NAPI_CPP_EXCEPTIONS"],
      "cflags!": ["-fno-exceptions"],
      "cflags_cc!": ["-fno-exceptions"],
      "xcode_settings": {
        "GCC_ENABLE_CPP_EXCEPTIONS": "YES"
      }
    }
  ]
}
