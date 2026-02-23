# コンパイラと基本設定
CC = gcc
CFLAGS = -Wall -Wextra -std=c99

# ディレクトリ設定
SRCDIR = src
OBJDIR = obj
TARGET = c-todo

# ソースファイルとオブジェクトファイル
SOURCES = $(SRCDIR)/main.c $(SRCDIR)/todo.c
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

# デフォルトターゲット: 実行ファイルをビルド
all: $(TARGET)

# 実行ファイルをビルド（オブジェクトファイルをリンク）
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

# ソースファイルをコンパイルしてオブジェクトファイルを生成
# %.o はパターンルール（任意の.oファイルにマッチ）
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -c -o $@ $<

# ビルド産物をクリーン
clean:
	rm -rf $(OBJDIR) $(TARGET)

# .PHONY: makeに「このターゲットはファイルではなくコマンド」と伝える
.PHONY: all clean
