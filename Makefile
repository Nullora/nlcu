CXX = clang++

VCPKG_DIR = C:/vcpkg/installed/x64-windows
CXXFLAGS = -std=c++20 -O2 -D_WIN32_WINNT=0x0A00 -DCPPHTTPLIB_OPENSSL_SUPPORT \
           -I$(VCPKG_DIR)/include -Icode/include -Icode/libs
LIBS = -L$(VCPKG_DIR)/lib -llibssl -llibcrypto -lws2_32 -lcrypt32 -luser32


TARGET = build/nlcu.exe
SRCS = code/src/*.cpp

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LIBS)

r:
	./$(TARGET)

a:
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LIBS)
	./$(TARGET)
