# atcoder-docker

AtCoder 用の Docker 環境。C++ / Python (CPython, PyPy) と AtCoder Library に対応。
問題の取得・テスト・提出は [atcoder-env](../atcoder-env) の `atcoder` コマンドを使う。

## バージョン

2025/10 言語アップデート後のジャッジに合わせている。

- C++23 (GCC 15.2.0): AC Library 1.6, GMP, Boost 1.83, Eigen
- CPython 3.13.7: [docker/requirements.txt](docker/requirements.txt)
- PyPy 3.11-v7.3.20: [docker/requirements-pypy.txt](docker/requirements-pypy.txt)

## 構成

```
templates/      テンプレート
problems/       problems/<contest>/<task>/
atcoder.toml    atcoder コマンドの設定
docker/         Dockerfile
scripts/        タスク用
.vscode/        タスク, デバッグ設定
.devcontainer/
```

## セットアップ

atcoder-env をこのリポジトリと同じ階層に置く。別の場所にあるなら `.env` に書く。

```
ATCODER_ENV_DIR=../path/to/atcoder-env
```

VSCode で「Dev Containers: Reopen in Container」。端末からなら:

```powershell
docker compose run --rm atcoder bash
```

## VSCode タスク

問題ごとのタスクは、開いているファイルの問題ディレクトリで実行される。言語は拡張子で決まる。

- AtCoder: ログイン
- AtCoder: コンテスト準備 (problems/<contest>/ を作って A を開く)
- AtCoder: テスト (Ctrl+Shift+B)
- AtCoder: テスト (PyPy)
- AtCoder: サンプルを指定して実行
- AtCoder: 標準入力で実行
- AtCoder: 提出
- AtCoder: 提出 (PyPy)
- C++: デバッグビルド (a.debug, ASan/UBSan)

F5 で tests/sample-1.in を入力にしてデバッグできる。

## コマンド

```bash
atcoder login
atcoder contest abc300
cd problems/abc300/a
atcoder test
atcoder test -l pypy
atcoder run 2
atcoder submit
```

## メモ

- ログインはブラウザの Cookie `REVEL_SESSION` を貼る。セッションは名前付きボリューム `atcoder-env-home` に入る
- CAPTCHA が要る提出はブラウザの提出ページが開く。コンテナからクリップボードは使えない
- requirements を変えたときや atcoder-env を更新したときは Rebuild Container (`docker compose build`)
- スタックサイズは無制限にしてある
