CXX = clang++

VCPKG_DIR = C:/vcpkg/installed/x64-windows
CXXFLAGS = -std=c++20 -O2 -D_WIN32_WINNT=0x0A00 -DCPPHTTPLIB_OPENSSL_SUPPORT \
           -I$(VCPKG_DIR)/include -Icode/include -Icode/libs
LIBS = -L$(VCPKG_DIR)/lib -llibssl -llibcrypto -lws2_32 -lcrypt32 -luser32

TARGET = build/nlcu.exe
SRCS = $(wildcard code/src/*.cpp)

.PHONY: all r a d clean

all: $(TARGET)

$(TARGET): $(SRCS)
	@if not exist build mkdir build
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LIBS)

r:
	build\nlcu.exe

a: $(TARGET)
	build\nlcu.exe

d: $(TARGET)
	@if not exist dist mkdir dist
	copy /Y build\nlcu.exe dist\ >nul
	copy /Y "$(subst /,\,$(VCPKG_DIR))\bin\libcrypto-3-x64.dll" dist\ >nul
	copy /Y "$(subst /,\,$(VCPKG_DIR))\bin\libssl-3-x64.dll" dist\ >nul
	@echo packaged into dist/

c:
	@if exist build rmdir /S /Q build
	@if exist dist rmdir /S /Q dist
