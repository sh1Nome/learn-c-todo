# todo-c

C言語の学習用プロジェクト。ファイルベースのTODOリスト管理ツール。

## 仕様

### コマンド

- `todo-c create <description>` - TODOを作成（ID自動採番）
- `todo-c ls` or `todo-c list` - 未完了のTODOを表示
- `todo-c update <id> <description>` - TODOの説明を更新
- `todo-c done <id>` - TODOを完了状態に変更

### データ形式

`~/todo-c.csv` に保存：

```csv
id,description,completed
1,買い物,0
2,レポート,1
```

## インストール

```bash
make
```

`make clean` でクリーン。
