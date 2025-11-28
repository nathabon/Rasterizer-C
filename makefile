COMPILER = clang++

SOURCE_LIBS = -Ilib/ -I/opt/homebrew/opt/libomp/include

OSX_OPT = -O3 -march=native -std=c++20 \
          -Xpreprocessor -fopenmp \
          -L/opt/homebrew/opt/libomp/lib -lomp \
          -Llib/ \
          lib/libraylib.a \
          -framework Metal -framework Foundation -framework Cocoa \
          -framework QuartzCore -framework CoreVideo \
          -framework IOKit -framework GLUT -framework OpenGL

OSX_OUT = bin/build_osx
CFILES = src/*.cpp

build_osx:
	$(COMPILER) $(CFILES) $(SOURCE_LIBS) -o $(OSX_OUT) $(OSX_OPT)

launch: build_osx
	./$(OSX_OUT)
