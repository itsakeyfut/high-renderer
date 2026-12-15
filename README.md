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

## 構成

UE のモジュールに倣い、層ごとに cuno のワークスペースのメンバー（ライブラリ）に分けている。
各モジュールからは、依存として書いたモジュールの `include/` だけが見える。

```text
Cuno.toml           ワークスペースの共通設定と依存の版
tools/              ビルドで使うスクリプト（シェーダーのコンパイル）
engine/core/        型、ログ、アサート、時間、ビルド構成
engine/platform/    ウィンドウと入力（GLFW はこの中だけで使う）
apps/sandbox/       エンジンの機能を試すアプリ
```

| cuno のプロファイル | 構成 | 最適化 | HR_CHECK |
|---|---|---|---|
| `dev`（既定） | Debug | なし | あり |
| `release` | Development | あり | あり |
| （未対応） | Shipping | あり | なし |

## cuno の改善点

このプロジェクトを cuno で作る中で見つかった、cuno の改善点。どれも cuno 0.6.0（MSVC 19.52、Windows 11）で再現を確かめた。

### 1. ワークスペース全体で使う独自プロファイルを書けない

UE の Shipping のように、「最適化に加えて、エンジンのライブラリにも `HR_BUILD_SHIPPING` を定義する」プロファイルを作りたいが、ワークスペースでは書く場所がない。

| 書いた場所 | 結果 |
|---|---|
| ワークスペースのルートの `Cuno.toml` に `[profile.shipping]` | `warning: unknown key 'profile' in Cuno.toml, ignored`。警告だけで、ビルドは進む |
| `[base]` で指すファイルに `[profile.shipping]` | `error: 'profile' cannot be written in a base` |
| アプリ（`apps/sandbox`）だけに `[profile.shipping]` と `[profile.shipping.build] defines` | 下の 2 と 3 の問題が出る |
| すべてのメンバーに同じ `[profile.shipping]` | `warning: core has [profile.shipping], which a dependency's build does not use` のあと、`error: 'core' would be built differently for two members of the workspace built together` |

- **期待すること**: `[workspace.profile.<name>]`（または `[workspace]` の下のプロファイル）を書け、全メンバーとその依存が同じ設定でビルドされること。
- 補足: ルートに書いた `[profile]` が警告だけで無視されるのは、「黙って間違えない」の方針からすると、エラーにした方がよいかもしれない。

### 2. プロファイルの `defines` が、依存のライブラリに渡らない

アプリにだけ `[profile.shipping]` を書き、`cuno build -p sandbox --profile shipping -v` で依存の `core` のコンパイルを見ると、`/O2` と `/DNDEBUG` は付くが、`/DHR_BUILD_SHIPPING=1` は付かない（`core` に `#ifdef HR_BUILD_SHIPPING` / `#error` を置いても、エラーにならない）。

```toml
# apps/sandbox/Cuno.toml
[profile.shipping]
inherits = "release"

[profile.shipping.build]
defines = ["HR_BUILD_SHIPPING=1"]
```

- **困ること**: ヘッダのマクロ（`HR_CHECK` を消すかどうか）の判定が、アプリと `core` で食い違う。ヘッダのインライン関数やマクロが ODR 違反になりうる。
- **cuno の判定**: 仕様どおり。依存は、利用者の `defines` も自分の `[profile.*]` も使わず、受け継ぐのはバイナリの互換性に関わる最適化の設定だけ（dependencies.md「依存とともにビルドする」）。
- **期待すること**: このルールは変えなくてよい。レシピのような外部のライブラリが、利用者のマクロで中身を変えられないのは正しい。困ったのは、依存が同じワークスペースのメンバーのときだけで、これは 1 のワークスペースで共有するプロファイルが全メンバーにかかれば解決する。

### 3. ルートから独自プロファイルでビルドすると、プロファイルを持たないメンバーでエラーになる

アプリにだけ `[profile.shipping]` を書いて、ルートで `cuno build --profile shipping` を実行すると次のエラーになる。`-p sandbox` を付ければ通る。

```text
error: no profile named `shipping` in `core`
help: use dev or release
```

- **cuno の判定**: 仕様どおり。ビルドするメンバーのどれかがそのプロファイルを持たなければエラーにする（build.md「プロファイル」）。
- **期待すること**: このエラーは変えなくてよい。黙って別の設定でビルドしないための正しい動き。1 のワークスペースで共有するプロファイルが入れば、全メンバーがプロファイルを持つので起きなくなる。

### 4. カスタムルールのプログラムが、Visual Studio の環境の PATH で選ばれる

ルールに `dxc` と書くと、Vulkan SDK の dxc（SPIR-V を出力できる）ではなく、Windows SDK の dxc が選ばれる。MSVC の環境では、Windows SDK の `bin` が PATH の先頭に足されるため。

```toml
[[build.rule]]
inputs  = ["shaders/vs/*.hlsl"]
command = ["dxc", "-spirv", "-T", "vs_6_6", "-E", "main", "{in}", "-Fo", "{out}"]
outputs = ["shaders/{stem}.spv"]
```

```text
Running `"C:\Program Files (x86)\Windows Kits\10\bin\10.0.28000.0\x64\dxc.exe" -spirv ...`
dxc failed : SPIR-V CodeGen not available. Please recompile with -DENABLE_SPIRV_CODEGEN=ON.
```

- **今の回避策**: `%VULKAN_SDK%\Bin\dxc.exe` を呼ぶ PowerShell のスクリプト（`tools/compile-hlsl.ps1`）を経由している。プログラムの名前に環境変数を書けず、`cmd /c` を通すと日本語のコメントで壊れるため、`.ps1` を UTF-8（BOM 付き）で書き、`powershell -NoProfile -ExecutionPolicy Bypass -File` で呼んでいる。
- **期待すること**: 次のどれか。
  - `command` のプログラムに環境変数を書ける（例: `"${VULKAN_SDK}/Bin/dxc.exe"`）。
  - ルールのプログラムは、ビルドの環境を足す前の PATH から探す。
  - `[toolchain.paths]` のように、ルールのプログラムの場所を指定できる。

### 5. ルールに、依存ファイルだけを書くコマンドを分けて書けない

dxc は `-MD -MF <file>` を付けると、依存ファイルだけを書いて、コードを生成しない（glslc や Clang と違う）。`{depfile}` を使って include の変更を追跡するには、dxc を 2 回呼ぶ必要があり、そのためだけにラッパースクリプトが要る。

- **期待すること**: 1 つのルールに、複数のコマンドを順に書けること（例: `commands = [[...コンパイル...], [...依存ファイル...]]`）。または、依存ファイルを書くコマンドを別に指定できること。

### 6. 入力が 1 つもないルールを、先に書いておけない

`inputs` のパターンがどのファイルにも一致しないとエラーになるので、コンピュートシェーダーのルール（`shaders/cs/*.hlsl`）は、最初のコンピュートシェーダーを書くまで足せない。シェーダーのステージごとのルールを、最初からそろえておけない。

- **期待すること**: ルールごとに、一致しなくてもよいことを書けること（例: `allow-empty = true`）。既定のエラーは、書き間違いを見つけるのに役立つので残す。

### 7. ルールで作ったファイルを、実行時に見つける方法がない（これから困る見込み）

シェーダーの `.spv` は `target/<プロファイル>/gen/<パッケージ名>/shaders/` に作られるが、実行ファイルはそれを探す方法を持たない。実行ファイルからの相対パスを決め打ちすると、cuno の出力先の構成に依存する。

- **期待すること**: 次のどれか。
  - ルールの出力を、実行ファイルの隣にコピーする設定。
  - 生成先のパスをマクロで渡す設定（例: `CUNO_GEN_DIR`）。

### 8. ワークスペースのメンバーの `Cuno.toml` にある知らないキーが、警告なしで無視される

メンバー（`engine/platform/Cuno.toml`）で `[dependencies]` を `[depedencies]` と書き間違えたところ、何の警告も出ずに依存の表ごと無視された。`core` と `glfw` が依存から消え、`Cuno.lock` から `glfw` が外れ（`Removing glfw v3.5.1`）、`#include "Core/Types.h"` が見つからないというコンパイルエラーで初めて気づいた。

```toml
# engine/platform/Cuno.toml
[depedencies]          # 書き間違い
core = { workspace = true }
glfw = { workspace = true }
```

```text
     Locking platform v0.1.0
    Removing glfw v3.5.1
   Compiling platform v0.1.0 (msvc 19.52.37032)
...\engine\platform\include\Platform/Input.h(3): fatal error C1083: include ファイルを開けません。'Core/Types.h'
error: could not compile `platform`
```

同じ書き間違いでも、単独のパッケージ（ワークスペースではない）やワークスペースのルートでは、次の警告が出る。ワークスペースのメンバーのときだけ出ない。

```text
warning: unknown key `depedencies` in Cuno.toml, ignored
```

- **期待すること**: メンバーの `Cuno.toml` でも、単独のパッケージと同じく知らないキーを警告すること。できれば、近い名前を示すこと（`did you mean [dependencies]?`）。「黙って間違えない」の方針からすると、依存の表のように無視されると影響の大きいキーでは、エラーにしてもよい。