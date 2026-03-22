TARGET = hexview.exe

SRC = hexview.cpp

all:
	cl /EHsc $(SRC) /Fe:$(TARGET)

clean:
	del *.obj $(TARGET)