CC := gcc

APP_BIN		:= app
TEST_BIN 	:= run_test
SRC 		:= ./src
OUT 		:= ./out
INC 		:= ./inc
TEST		:= ./tests
 
C_ALL 		:= $(wildcard $(SRC)/*.c)
TEST_SRC	:= $(wildcard $(TEST)/*.c)

OBJ 		:= $(C_ALL:$(SRC)/%.c=$(OUT)/%.o)
TEST_OBJ	:= $(filter-out $(OUT)/main.o,$(OBJ))

C_FLAGS := -std=c11 -I $(INC) -I $(SRC) $(shell sdl2-config --cflags) -fopenmp -MMD -MP
LDLIBS := -lm -lSDL2



ifeq ($(d), 1)
	C_FLAGS += -DDEBUG -Wall -Werror -Wextra -O0 -g
else 
	C_FLAGS += -DNDEBUG -O3 -march=native -funroll-loops
endif

run: $(APP_BIN)
	./$(APP_BIN)

$(APP_BIN): $(OBJ)
	$(CC) -fopenmp -o $@ $(OBJ) $(LDLIBS)

$(TEST_BIN): $(TEST_SRC) $(TEST_OBJ)
	$(CC) $(C_FLAGS) $(TEST_SRC) $(TEST_OBJ) -o $@ $(LDLIBS)

$(OUT)/%.o: $(SRC)/%.c | $(OUT)
	$(CC) $(C_FLAGS) -o $@ -c $<
	
$(OUT):
	mkdir -p $(OUT)


.PHONY: clean

clean:
	@rm -f $(OUT)/*.o $(OUT)/*.d *.exe app 

test: $(TEST_BIN)
	./$(TEST_BIN)

-include $(OBJ:.o=.d)