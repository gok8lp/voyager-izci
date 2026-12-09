# RAYLIB: web için derlenmiş raylib 5.5 dizini (include/ ve lib/libraylib.a içerir)
RAYLIB ?= raylib
KAYNAK := $(wildcard src/*.c)
BASLIK := $(wildcard src/*.h)
UYARI := -std=c99 -Wall -Wextra

.PHONY: web native temizle

web: build/index.html

build/index.html: $(KAYNAK) $(BASLIK) web/kabuk.html web/kabuk.js web/baslat.js
	mkdir -p build
	emcc $(UYARI) -O2 $(KAYNAK) -I$(RAYLIB)/include $(RAYLIB)/lib/libraylib.a \
		-sUSE_GLFW=3 -sALLOW_MEMORY_GROWTH=1 -DPLATFORM_WEB \
		--preload-file assets --shell-file web/kabuk.html --pre-js web/kabuk.js \
		-o build/index.html
	cp web/baslat.js build/baslat.js

native:
	mkdir -p build
	gcc $(UYARI) -O2 $(KAYNAK) -o build/voyager-izci -lraylib -lm

temizle:
	rm -rf build
