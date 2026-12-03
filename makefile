COMPILER = clang++

SOURCE_LIBS = -Ilib/ -I/opt/homebrew/opt/libomp/include -Ilib/

OSX_OPT = -O3 -march=native -std=c++20 \
          -Xpreprocessor -fopenmp \
          -L/opt/homebrew/opt/libomp/lib -lomp \
          -Llib/\
          lib/libraylib.a \
          -framework Metal -framework Foundation -framework Cocoa \
          -framework QuartzCore -framework CoreVideo \
          -framework IOKit -framework GLUT -framework OpenGL

OSX_OUT_RENDERER = bin/build_osx_renderer
OSX_OUT_MINECRAFT = bin/build_osx_minecraft
CFILES_RENDERER = src/*.cpp
# CFILES_MINECRAFT = src/minecraft/*.cpp

build_osx_renderer:
	$(COMPILER) $(CFILES_RENDERER) $(SOURCE_LIBS) -o $(OSX_OUT_RENDERER) $(OSX_OPT)

build:
	$(build_osx_renderer)

renderer: build_osx_renderer
	./$(OSX_OUT_RENDERER)

minecraft: build_osx_minecraft
	./$(OSX_OUT_MINECRAFT)