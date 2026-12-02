
[![DebugBuild](https://github.com/Hana-Suyama/NNEngine/actions/workflows/DebugBuild.yml/badge.svg)](https://github.com/Hana-Suyama/NNEngine/actions/workflows/DebugBuild.yml)

[![ReleaseBuild](https://github.com/Hana-Suyama/NNEngine/actions/workflows/ReleaseBuild.yml/badge.svg)](https://github.com/Hana-Suyama/NNEngine/actions/workflows/ReleaseBuild.yml)

[![DevelopmentBuild](https://github.com/Hana-Suyama/NNEngine/actions/workflows/DevelopmentBuild.yml/badge.svg)](https://github.com/Hana-Suyama/NNEngine/actions/workflows/DevelopmentBuild.yml)

# NNEngine

[![DebugBuild](https://github.com/Hana-Suyama/NNEngine/actions/workflows/DebugBuild.yml/badge.svg)](https://github.com/Hana-Suyama/NNEngine/actions/workflows/DebugBuild.yml)
[![ReleaseBuild](https://github.com/Hana-Suyama/NNEngine/actions/workflows/ReleaseBuild.yml/badge.svg)](https://github.com/Hana-Suyama/NNEngine/actions/workflows/ReleaseBuild.yml)
[![DevelopmentBuild](https://github.com/Hana-Suyama/NNEngine/actions/workflows/DevelopmentBuild.yml/badge.svg)](https://github.com/Hana-Suyama/NNEngine/actions/workflows/DevelopmentBuild.yml)

**C++ / DirectX 12を使用して開発した自作3Dゲームエンジンです。**

描画処理を中心に、モデル管理、ライティング、アニメーション、パーティクル、ポストエフェクトなど、ゲーム開発に必要な機能の実装に取り組んでいます。

現在は、エンジンの機能拡張と設計の改善を進めています。

---

## Screenshots

<img width="1597" height="897" alt="NNEngine" src="https://github.com/user-attachments/assets/bdc821d9-558e-4140-af09-c09d7847259f" />

---

## Features

### Graphics

- DirectX 12を使用した3D描画基盤
- 3Dモデルの読み込み・描画
- スプライト描画
- スカイボックス
- マテリアル管理
- ディレクショナルライト、ポイントライト、スポットライト、エリアライト
- スキニングアニメーション
- GPUパーティクル

### Post Effects

以下のポストエフェクトを実装しています。

- Grayscale
- Sepia
- Vignette
- Gaussian Blur
- Box Filter
- Radial Blur
- Luminance Based Outline
- Depth Based Outline
- Dissolve
- Random

### Game Systems

- シーン管理
- AABB / Sphereによる衝突判定
- 衝突判定レイヤー・マスク
- JSON形式のレベルデータ読み込み
- キーボード・ゲームパッド入力
- XAudio2によるサウンド再生
- DeltaTimeを利用した時間管理

### Debug

- ImGuiによるデバッグUI
- カメラ・ライトのパラメータ編集
- デバッグカメラ
- FPS・時間情報の表示

---

## Technology

| 項目 | 使用技術 |
|---|---|
| Language | C++20 |
| Graphics API | DirectX 12 |
| Shader | HLSL |
| IDE | Visual Studio |
| Model Loading | Assimp |
| Texture Processing | DirectXTex |
| Debug UI | Dear ImGui |
| JSON | nlohmann/json |
| Audio | XAudio2 |
| Input | DirectInput / XInput |
| CI | GitHub Actions |

---

## Directory Structure

```text
NNEngine/
├── .github/
│   └── workflows/              # GitHub Actions
│
├── ImGui/                      # ImGuiプロジェクト
│
└── project/
    ├── 2025_CG2_DirectX.sln
    ├── 2025_CG2_DirectX/
    │   ├── engine/             # エンジン本体
    │   │   ├── Animation/      # アニメーション
    │   │   ├── Audio/          # サウンド管理
    │   │   ├── Camera/         # カメラ
    │   │   ├── Collider/       # 衝突判定
    │   │   ├── Input/          # 入力管理
    │   │   ├── Light/          # ライティング
    │   │   ├── Model/          # モデル管理
    │   │   ├── Object3D/       # 3Dオブジェクト
    │   │   ├── Particle/       # パーティクル
    │   │   ├── PostEffect/     # ポストエフェクト
    │   │   ├── Scene/          # シーン管理
    │   │   ├── Sprite/         # スプライト
    │   │   └── Time/           # 時間管理
    │   │
    │   └── application/        # アプリケーション
    │       ├── STG/
    │       └── SampleScene/
    │
    ├── externals/              # 外部ライブラリ
    │   ├── assimp/
    │   ├── DirectXTex/
    │   ├── imgui/
    │   └── nlohmann_json/
    │
    └── resources/
        ├── shaders/            # HLSLシェーダー
        ├── levels/             # レベルデータ
        └── ...                 # モデル・テクスチャ等
```

---

## Build

### Requirements

- Windows x64
- Visual Studio 2026
- MSVC v145 C++ Build Tools
- Windows SDK
- C++20対応環境

### Build Steps

1. リポジトリをCloneする。

```bash
git clone https://github.com/Hana-Suyama/NNEngine.git
```

2. `project/2025_CG2_DirectX.sln` をVisual Studioで開く。

3. プラットフォームを `x64` に設定する。

4. ビルド構成を選択する。

   - Debug
   - Development
   - Release

5. ソリューションをビルドする。

実行ファイルは `generated/outputs/` 以下に出力されます。

※リソースは相対パスで読み込んでいるため、実行時の作業ディレクトリは `project/` に設定してください。

---

## GitHub Actions

GitHub Actionsを利用して、以下のビルド構成の自動ビルドを行っています。

- Debug
- Development
- Release

各構成についてWindows環境でx64ビルドを実行しています。

---

## External Libraries

本プロジェクトでは以下のライブラリを使用しています。

- [Assimp](https://github.com/assimp/assimp)
- [DirectXTex](https://github.com/microsoft/DirectXTex)
- [Dear ImGui](https://github.com/ocornut/imgui)
- [nlohmann/json](https://github.com/nlohmann/json)

各ライブラリのライセンスに従って利用しています。

---

## Author

Hana Suyama

