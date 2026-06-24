CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I.
DEPFLAGS = -MMD -MP

# Detect OS
ifeq ($(OS),Windows_NT)
    TARGET = judge.exe
    LDFLAGS = -lws2_32 -lshell32
    MKDIR = mkdir
    RMDIR = rmdir /s /q
    RMFILE = del /q
else
    TARGET = judge
    LDFLAGS = 
    MKDIR = mkdir -p
    RMDIR = rm -rf
    RMFILE = rm -f
endif

SRCDIRS = vfs ds domain logic server .
SRC = $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.cpp))

OBJDIR = build
OBJ = $(patsubst %.cpp, $(OBJDIR)/%.o, $(SRC))
DEPS = $(OBJ:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $@ $(LDFLAGS)

ifeq ($(OS),Windows_NT)
$(OBJDIR)/%.o: %.cpp
	@if not exist "$(subst /,\,$(dir $@))" mkdir "$(subst /,\,$(dir $@))"
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@
else
$(OBJDIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@
endif

clean:
	-$(RMDIR) $(OBJDIR)
	-$(RMFILE) $(TARGET)

-include $(DEPS)
