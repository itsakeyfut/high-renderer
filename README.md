# high-renderer

## 目的
- Unreal Engine のレンダラーの仕組みを理解するために作る
- cuno が C++ 開発で使いやすいかどうかを確かめる

## 実行環境

- Windows 11、Visual Studio（MSVC、C++23）
- [cuno](https://github.com/itsakeyfut/cuno) 0.5.0 以降
- Vulkan SDK 1.4（環境変数 `VULKAN_SDK` が必要。シェーダーのコンパイルに SDK の `dxc` を使う）

## ビルド・実行

```sh
cuno build
cuno run
```
