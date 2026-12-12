# HLSL のシェーダー 1 つを、Vulkan SDK の dxc で SPIR-V にコンパイルし、依存ファイルを書く。
# 使い方: compile-hlsl.ps1 <プロファイル> <入力> <出力> <依存ファイル>
#
# MSVC の環境では Windows SDK の dxc が PATH の先頭に来るが、それは SPIR-V を出力できない。
# そのため Vulkan SDK の dxc を直接呼ぶ。
# dxc は -MD/-MF を付けるとコード生成をしないので、コンパイル用と依存ファイル用に 2 回実行する。
# 日本語のコメントを PowerShell 5.1 に正しく読ませるため、このファイルは UTF-8 (BOM 付き) で保存する。
param(
    [Parameter(Mandatory)] [string] $ShaderProfile,
    [Parameter(Mandatory)] [string] $InputPath,
    [Parameter(Mandatory)] [string] $OutputPath,
    [Parameter(Mandatory)] [string] $DepfilePath
)

if (-not $env:VULKAN_SDK) {
    [Console]::Error.WriteLine('error: VULKAN_SDK is not set')
    exit 1
}
$dxc = Join-Path $env:VULKAN_SDK 'Bin\dxc.exe'

# SPIR-V へのコンパイル
#   -fspv-target-env=vulkan1.3 : Vulkan 1.3 向けの SPIR-V
#   -HV 2021                   : HLSL 2021（テンプレート、演算子オーバーロード）
#   -Zpc                       : 行列を column-major で詰める（GLM と同じ並び）
& $dxc -spirv '-fspv-target-env=vulkan1.3' -HV 2021 -Zpc -T $ShaderProfile -E main -I shaders $InputPath -Fo $OutputPath
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

# #include したファイルの一覧（Makefile 形式）。cuno はこれを見て差分ビルドする
& $dxc -spirv -HV 2021 -T $ShaderProfile -E main -I shaders $InputPath -Fo $OutputPath -MD -MF $DepfilePath
exit $LASTEXITCODE