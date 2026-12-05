BUILD_DIR = $$PWD/build


.PHONY: first
first: build


.PHONY: build

BUILD_TYPE := Release	# Release, Debug

build:
	cmake -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=$(BUILD_TYPE)
	cmake --build $(BUILD_DIR)


.PHONY: test
test: build
	ctest --output-on-failure --test-dir build/test


.PHONY: clean
clean:
	rm -rf build/


.PHONY: format
format:
	find src/ -type f \( -name '*.h' -or -name '*.cpp' \) -exec clang-format -i {} +


.PHONY: format/check
format/check:
	find src/ -type f \( -name '*.h' -or -name '*.cpp' \) -exec clang-format --dry-run -Werror {} +
