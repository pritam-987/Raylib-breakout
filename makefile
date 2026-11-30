WEB_INC := deps/web/include
WEB_LIB := deps/web/lib
WEB_SHELL := external/raylib/src/shell.html

.PHONY: default web web-lib serve-web clean-web

default:
	gcc main.c -o main \
		-Iinclude -Llib \
		-lraylib -lGL -lm -lpthread -ldl -lrt -lX11

web: web-lib
	mkdir -p web
	emcc -std=gnu99 -DPLATFORM_WEB \
		-I$(WEB_INC) \
		main.c -o web/index.html \
		-L$(WEB_LIB) -lraylib \
		-s USE_GLFW=3 \
		-s ASYNCIFY \
		-s ALLOW_MEMORY_GROWTH=1 \
		--shell-file $(WEB_SHELL) \
		--preload-file sounds

web-lib:
	emcmake cmake -S external/raylib -B build/raylib-web \
		-DPLATFORM=Web \
		-DCMAKE_INSTALL_PREFIX=$(CURDIR)/deps/web
	cmake --build build/raylib-web --target install

serve-web:
	emrun web/index.html

clean-web:
	rm -rf web
