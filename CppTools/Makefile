# Specify the C++ compiler to use
CXX=g++

# lib include directories
LIB_INCLUDES=-Iinclude/ -Iinclude/console -Iinclude/csv -Iinclude/utils -Iinclude/unity  -Iinclude/thread -Iinclude/tlog

# Specify the flags to use for compiling C++ code
# -Werror=return-type: a non-void function without return is undefined behavior
CXXFLAGS=-std=c++11 -Wall -Wextra -Wunused -pedantic -Werror=return-type -fPIC $(LIB_INCLUDES)

# Specify the flags to use for creating a static library
ARFLAGS=rcs

# Specify the source files to compile
SRCS=$(wildcard src/*.cpp)

# Unit tests: one Unity executable per test/src/test_<Module>.cpp
UTEST_SRCS=$(wildcard test/src/test_*.cpp)
UTEST_INCLUDES=-Itest/include
UTEST_BIN_DIR=test/bin
UTEST_EXES=$(patsubst test/src/%.cpp,$(UTEST_BIN_DIR)/%,$(UTEST_SRCS))

# Specify the object directory
OBJ_DIR=obj

# Specify the object files to create from the source files
OBJS=$(patsubst src/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))

# Specify the name of the library to create
LIB=libcpptools.a

# Specify the name of the shared library to create
SHLIB=libcpptools.so

# Specify the binary directory
BIN_DIR=bin

#pkg name
PKG=cpptools

# pkg version
VERSION=0.1.0.0

# lib package
PKG_FILE=$(PKG)_$(VERSION).tar.gz

# Specify the targets that are not files
.PHONY: all clean pkg build-test run-test test

# Specify the default target to build
all: $(BIN_DIR)/$(LIB) $(BIN_DIR)/$(SHLIB) pkg build-test run-test

# Specify the target to build the static library
$(BIN_DIR)/$(LIB): $(OBJS)
	mkdir -p $(BIN_DIR)
	printf "\n\n# Building static library...\n"
	ar $(ARFLAGS) $@ $^

# Specify the target to build the shared library
$(BIN_DIR)/$(SHLIB): $(OBJS)
	mkdir -p $(BIN_DIR)
	printf "\n\n# Building shared library...\n"
	$(CXX) -shared -o $@ $^

# Specify the target to clean up the object and library files
clean:
	printf "\n\n# Cleaning project...\n"
	rm -f $(OBJS) $(BIN_DIR)/$(LIB) $(BIN_DIR)/$(SHLIB) pkg/$(PKG_FILE)
	rm -rf $(UTEST_BIN_DIR)

# Specify the target to create object files from source files
$(OBJ_DIR)/%.o: src/%.cpp
	mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# create a package to be used on other projects
pkg:
	printf "# Packaging library..."
	mkdir -p pkg
	tar -czvf $(PKG_FILE) bin/ include/
	mv $(PKG_FILE)  pkg/

build-test: $(UTEST_EXES)

$(UTEST_BIN_DIR)/%: test/src/%.cpp test/include/test_helpers.h $(BIN_DIR)/$(LIB)
	mkdir -p $(UTEST_BIN_DIR)
	$(CXX) $(CXXFLAGS) $(UTEST_INCLUDES) $< -o $@ $(BIN_DIR)/$(LIB) -pthread

# Runs every test executable; fails if any of them fails.
run-test: build-test
	printf "\n\n# Running Unity Tests...\n"
	@failed=0; \
	for t in $(UTEST_EXES); do \
		printf "\n## %s\n" "$$t"; \
		$$t || failed=1; \
	done; \
	exit $$failed

test: run-test
