BINARY := plazza
BUILD_DIR := build
CMAKE := cmake

.PHONY: all clean fclean re run build_quiet

all:
	@mkdir -p $(BUILD_DIR)
	@cd $(BUILD_DIR) && $(CMAKE) ..
	@$(CMAKE) --build $(BUILD_DIR) -- -j$(shell nproc)

clean:
	@rm -rf $(BUILD_DIR)

fclean: clean
	@rm -f $(BINARY)

re: fclean all

ARGS := $(filter-out run,$(MAKECMDGOALS))
run: all
	@printf '\033[1;36m========================================\033[0m\n'
	@printf '\033[1;32m Build finished — launching binary now...\033[0m\n'
	@printf '\033[1;36m========================================\033[0m\n'
	@./$(BINARY) $(ARGS)

%:
	@:
