# ============================================================================
# MAKEFILE - One-Hot Encoder Project
# ============================================================================
# Bu Makefile, C projesini derlemek, çalıştırmak ve temizlemek için
# kullanılan otomatik derleme komutlarını içerir.
#
# Kullanım:
#   make          -> Projeyi derler
#   make clean    -> Derlenmiş dosyaları siler
#   make run      -> Derler ve çalıştırır
#   make rebuild  -> Temizler ve yeniden derler
# ============================================================================

# ----------------------------------------------------------------------------
# DEĞİŞKENLER (Variables)
# ----------------------------------------------------------------------------
# Bu değişkenler Makefile içinde kullanılan ayarları tanımlar

# CC: Kullanılacak derleyici (C Compiler)
# gcc = GNU Compiler Collection
CC = gcc

# CFLAGS: Derleyici bayrakları (Compiler Flags)
# -Wall: Tüm uyarıları göster (Warning all)
# -Wextra: Ekstra uyarıları göster
# -O2: Optimizasyon seviyesi 2 (hız için)
# -std=c99: C99 standardını kullan
CFLAGS = -Wall -Wextra -O2 -std=c99

# TARGET: Oluşturulacak çalıştırılabilir dosyanın adı
TARGET = onehot

# SRC_DIR: Kaynak kodların bulunduğu dizin
SRC_DIR = src

# SOURCES: Derlenecek kaynak dosyaları
# Burada sadece main.c var
SOURCES = $(SRC_DIR)/main.c

# OBJECTS: Derlemeden oluşacak object dosyaları
# .c dosyalarını .o dosyalarına çevirir
# Örnek: src/main.c -> src/main.o
OBJECTS = $(SOURCES:.c=.o)

# ----------------------------------------------------------------------------
# PHONY HEDEFLER
# ----------------------------------------------------------------------------
# .PHONY: Bu hedeflerin dosya adı değil, komut adı olduğunu belirtir
# Eğer "clean" adında bir dosya olsa bile, "make clean" komutu çalışır
.PHONY: all clean run rebuild help

# ----------------------------------------------------------------------------
# ANA HEDEF (Default Target)
# ----------------------------------------------------------------------------
# "make" yazıldığında çalışacak varsayılan hedef
# Bu hedef TARGET (onehot) dosyasını oluşturur
all: $(TARGET)

# ----------------------------------------------------------------------------
# DERLEME KURALI (Build Rule)
# ----------------------------------------------------------------------------
# Bu kural çalıştırılabilir dosyayı nasıl oluşturacağını tanımlar
#
# Sözdizimi: hedef: bağımlılıklar
#            	komut
#
# $(TARGET): Oluşturulacak dosya (onehot)
# $(OBJECTS): Bağımlı olduğu dosyalar (main.o)
$(TARGET): $(OBJECTS)
	@echo "============================================"
	@echo "🔨 Proje derleniyor..."
	@echo "============================================"
	# $@ = hedef dosya adı (onehot)
	# $^ = tüm bağımlılıklar (main.o)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "✅ Derleme başarılı! Çalıştırılabilir dosya: $(TARGET)"
	@echo ""

# ----------------------------------------------------------------------------
# OBJECT DOSYALARI OLUŞTURMA (Pattern Rule)
# ----------------------------------------------------------------------------
# Bu kural .c dosyalarını .o dosyalarına nasıl çevireceğini tanımlar
#
# %.o: %.c  -> Herhangi bir .o dosyası, aynı isimli .c dosyasına bağlıdır
# Örnek: main.o için main.c gereklidir
%.o: %.c
	@echo "📝 Derleniyor: $<"
	# $< = ilk bağımlılık (main.c)
	# $@ = hedef (main.o)
	# -c = Sadece derle, linkleme yapma
	$(CC) $(CFLAGS) -c $< -o $@

# ----------------------------------------------------------------------------
# TEMİZLEME (Clean)
# ----------------------------------------------------------------------------
# Derlemeden oluşan tüm dosyaları siler
clean:
	@echo "============================================"
	@echo "🧹 Temizlik yapılıyor..."
	@echo "============================================"
	# -f = force (hata vermeden sil)
	# -r = recursive (dizinleri de sil)
	rm -f $(TARGET)
	rm -f $(OBJECTS)
	rm -f embeddings.txt
	@echo "✅ Temizlik tamamlandı!"
	@echo ""

# ----------------------------------------------------------------------------
# ÇALIŞTIRMA (Run)
# ----------------------------------------------------------------------------
# Projeyi derler ve hemen çalıştırır
run: $(TARGET)
	@echo "============================================"
	@echo "🚀 Program çalıştırılıyor..."
	@echo "============================================"
	./$(TARGET)
	@echo ""
	@echo "✅ Program tamamlandı!"
	@if [ -f embeddings.txt ]; then \
		echo "📄 Çıktı dosyası oluşturuldu: embeddings.txt"; \
	fi
	@echo ""

# ----------------------------------------------------------------------------
# YENİDEN DERLEME (Rebuild)
# ----------------------------------------------------------------------------
# Önce temizlik yapar, sonra yeniden derler
rebuild: clean all
	@echo "✅ Yeniden derleme tamamlandı!"

# ----------------------------------------------------------------------------
# YARDIM (Help)
# ----------------------------------------------------------------------------
# Kullanılabilir komutları gösterir
help:
	@echo "============================================"
	@echo "📖 KULLANILABLE KOMUTLAR"
	@echo "============================================"
	@echo "make          : Projeyi derler"
	@echo "make clean    : Derlenmiş dosyaları siler"
	@echo "make run      : Derler ve çalıştırır"
	@echo "make rebuild  : Temizler ve yeniden derler"
	@echo "make help     : Bu yardım mesajını gösterir"
	@echo "============================================"
	@echo ""
	@echo "📝 Örnek Kullanım:"
	@echo "  1. make          # Derle"
	@echo "  2. ./onehot      # Çalıştır"
	@echo "  veya"
	@echo "  make run         # Derle ve çalıştır (tek komut)"
	@echo ""

# ============================================================================
# MAKEFILE AÇIKLAMALARI
# ============================================================================
#
# 1. DEĞİŞKENLER:
#    - CC: Hangi derleyici kullanılacak
#    - CFLAGS: Derleyici seçenekleri
#    - TARGET: Oluşturulacak program adı
#
# 2. HEDEFLER (Targets):
#    - all: Varsayılan hedef, projeyi derler
#    - clean: Temizlik yapar
#    - run: Derler ve çalıştırır
#    - rebuild: Temizler ve yeniden derler
#
# 3. ÖTOMATİK DEĞİŞKENLER:
#    $@ = Hedef dosya adı
#    $< = İlk bağımlılık
#    $^ = Tüm bağımlılıklar
#
# 4. PATTERN RULES:
#    %.o: %.c = Tüm .c dosyalarını .o'ya çevir
#
# 5. PHONY:
#    Dosya değil komut olduğunu belirtir
#
# ============================================================================
