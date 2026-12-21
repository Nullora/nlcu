CXX = clang++

VCPKG_DIR = C:/vcpkg/installed/x64-windows
CXXFLAGS = -std=c++20 -O2 -D_WIN32_WINNT=0x0A00 -DCPPHTTPLIB_OPENSSL_SUPPORT \
           -I$(VCPKG_DIR)/include -Icode/include -Icode/libs

LIBS = -L$(VCPKG_DIR)/lib -llibssl -llibcrypto -lws2_32 -lcrypt32 -luser32

TARGET = build/nlcu.exe
SRCS = $(wildcard code/src/*.cpp)

TSTSRCS = $(wildcard code/test/*.cpp)
CXXTSTFLAGS = -std=c++20 -O2 -D_WIN32_WINNT=0x0A00 -I$(VCPKG_DIR)/include -Icode/include -Icode/libs
TSTTARGET = code/test/build/tst.exe

.PHONY: all a sa r d z uz t

all: $(TARGET)

#build
$(TARGET): $(SRCS)
	@if not exist build mkdir build
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LIBS)

r:
	build\nlcu.exe
#soft all: attempt rebuild + run
sa: $(TARGET)
	build\nlcu.exe

#all: force rebuild + run
a:
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LIBS)
	build\nlcu.exe

#d: make dist and copy .dll .exe into it
d: $(TARGET)
	@if not exist dist mkdir dist
	copy /Y build\nlcu.exe dist\ >nul
	copy /Y "$(subst /,\,$(VCPKG_DIR))\bin\libcrypto-3-x64.dll" dist\ >nul
	copy /Y "$(subst /,\,$(VCPKG_DIR))\bin\libssl-3-x64.dll" dist\ >nul
	@echo packaged into dist/

#clean
c:
	@if exist build rmdir /S /Q build
	@if exist dist rmdir /S /Q dist

#zip dist into dist.zip
z:
	tar -a -c -f dist.zip dist

#unzip dist.zip into ext/dist/
uz:
	@if not exist ext mkdir ext
	tar -xf dist.zip -C ext

t:
	$(CXX) $(CXXTSTFLAGS) $(TSTSRCS) -o $(TSTTARGET) -luser32
	code\test\build\tst.exe
