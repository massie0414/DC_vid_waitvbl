# DC_vid_waitvbl

KallistiOS (KOS) の `vid_waitvbl()` を使った、ドリームキャスト向けのサンプルプログラムです。

## vid_waitvbl() とは

```c
#include <dc/video.h>   /* kos.h からもインクルードされます */

void vid_waitvbl(void);
```

垂直帰線期間 (VBlank) が始まるまでビジーループで待つ関数です。
メインループの先頭で呼ぶと、

- ループが 1 フレーム (NTSC で約 1/60 秒) ごとに 1 回だけ回るようになり、動きの速さが一定になる
- 画面の走査中ではなく VBlank 中にフレームバッファを書き換えるので、ちらつきやティアリングが起きにくくなる

という効果があります。

## サンプルの内容

640x480 / RGB565 の画面で、黄色い箱が跳ね回ります。
画面上部にはフレーム数と、1 秒あたりのループ回数を表示します。

| ボタン | 動作 |
| ------ | ---- |
| A      | `vid_waitvbl()` の ON / OFF を切り替える |
| START  | 終了する |

- **ON** (初期状態): ループ回数は約 60 回/秒になり、箱はなめらかに動きます。
- **OFF**: VBlank を待たずにループするので、ループ回数が大きく増え、箱が猛スピードで動いてちらつきます。

処理の中心は `main.c` のこの部分です。

```c
for(;;) {
    /* ...入力処理... */

    if(use_vbl)
        vid_waitvbl();      /* VBlank の開始まで待つ */

    /* 前の箱を消して、新しい位置に描く */
}
```

## 必要な環境

- [DreamSDK](https://www.dreamsdk.org/) を `C:\DreamSDK` にインストール済み (R4 で確認)
- [Flycast](https://github.com/flyinghead/flycast) を `C:\flycast\flycast.exe` に配置済み

## ビルド方法

### build.bat を使う (コマンドプロンプト / PowerShell)

```powershell
.\build.bat
```

`build.bat` は `C:\DreamSDK\usr\bin\bash.exe` を起動し、KOS の環境 (`environ.sh`) を読み込んでから `make` を実行します。
引数で make のターゲットを指定できます。

| コマンド               | 内容 |
| ---------------------- | ---- |
| `.\build.bat`          | `vid_waitvbl.elf` を作成 |
| `.\build.bat cdi`      | `vid_waitvbl.cdi` (ディスクイメージ) を作成 |
| `.\build.bat run`      | ELF を作成して Flycast で起動 |
| `.\build.bat run-cdi`  | CDI を作成して Flycast で起動 |
| `.\build.bat clean`    | 生成物を削除 |

### DreamSDK Shell を使う

DreamSDK Shell を開いてこのフォルダに移動し、`make` / `make cdi` などを実行します。

```sh
cd /c/apps/DC_vid_waitvbl
make cdi
```

## Flycast で動かす

### run.bat を使う

```powershell
.\run.bat
```

`C:\flycast\flycast.exe` で `vid_waitvbl.cdi` を起動します。
イメージがまだなければ、先に `build.bat` でビルドしてから起動します。

| コマンド          | 内容 |
| ----------------- | ---- |
| `.\run.bat`       | CDI を Flycast で起動 (`.\run.bat cdi` と同じ) |
| `.\run.bat elf`   | ELF を Flycast で起動 |

### その他の方法

`.\build.bat run-cdi` でも起動できます。
または、Flycast を起動して `vid_waitvbl.cdi` (または `vid_waitvbl.elf`) を開きます。
BIOS がなくても Flycast の HLE BIOS で起動できます。

Flycast の場所を変えたい場合は `FLYCAST` 変数で指定できます。

```sh
make run-cdi FLYCAST=/d/emu/flycast/flycast.exe
```

## CDI 作成の流れ

`make cdi` は次の手順でディスクイメージを作ります。

1. `sh-elf-objcopy` で ELF をバイナリに変換 (`vid_waitvbl.bin`)
2. `scramble` でスクランブルして `1ST_READ.BIN` を作成
3. `makeip` でブートセクタ `IP.BIN` を作成
4. `mkisofs` で ISO を作成
5. `cdi4dc` で CDI に変換

`makeip` は `libpng16-16.dll` を必要とするため、Makefile ではこのコマンドの実行時だけ `C:\DreamSDK\mingw64\bin` を PATH に追加しています。

## ファイル構成

| ファイル     | 内容 |
| ------------ | ---- |
| `main.c`     | サンプルプログラム本体 |
| `Makefile`   | KOS 用 Makefile (ELF / CDI 作成、Flycast 起動) |
| `build.bat`  | Windows から DreamSDK 環境で make を実行するバッチ |
| `run.bat`    | Flycast でサンプルを起動するバッチ |
