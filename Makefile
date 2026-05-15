CXX = x86_64-w64-mingw32-g++
CXXFLAGS = -std=c++23 -Wall -Wextra -Iinc
LDFLAGS = -ladvapi32 -lstdc++exp

TARGET = frogfetch.exe
OBJDIR = obj
SRCS = $(wildcard src/*.cpp) $(wildcard src/probes/*.cpp)
OBJS = $(patsubst src/%.cpp,$(OBJDIR)/%.o,$(SRCS))

.PHONY: all release debug clean

all: release

release: CXXFLAGS += -O3
release: $(TARGET)

debug: CXXFLAGS += -g -O0
debug: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

$(OBJDIR)/%.o: src/%.cpp | $(OBJDIR)/probes
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR)/probes: | $(OBJDIR)
	if not exist "$(OBJDIR)\probes" mkdir "$(OBJDIR)\probes"

$(OBJDIR):
	if not exist "$(OBJDIR)" mkdir "$(OBJDIR)"

clean:
	if exist "$(OBJDIR)" rmdir /S /Q "$(OBJDIR)"
	if exist "$(TARGET)" del /Q "$(TARGET)"
