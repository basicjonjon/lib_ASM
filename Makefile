NAME= libasm.a
EXE_M= test_mandatory
EXE_B= test_bonus

TEST_ARGS=


MAIN_M= main_mandatory.c
MAIN_B= main_bonus.c

#main_mandatory.c

FILES= ft_strlen \
		ft_strcpy \
		ft_strcmp \
		ft_write \
		ft_read \
		ft_strdup \
		

FILES_BONUS= ft_atoi_base \
		ft_list_push_front \
		ft_list_size \
		ft_list_sort \
		ft_list_remove_if

COMP_C= cc
COMP_C_FLAG= -Wall -Werror -Wextra -Iinclude -Lsrc

COMP= nasm
COMP_FLAG= -f elf64 

AR= ar rcs
AR_FLAG=

LINKER= ld
LINKER_FLAG=

OBJS_FOLDER= obj
SRCS_FOLDER= src
SRCS_BONUS_FOLDER= src_bonus

OBJ_EXT= .o
SRC_EXT= .s

OBJS_FILES= $(addprefix $(OBJS_FOLDER)/, $(addsuffix $(OBJ_EXT),$(FILES)))
OBJS_FILES_BONUS= $(addprefix $(OBJS_FOLDER)/, $(addsuffix $(OBJ_EXT),$(FILES_BONUS)))
SRC_FILES_BONUS= $(addprefix $(SRCS_BONUS_FOLDER)/, $(addsuffix $(SRC_EXT),$(FILES_BONUS)))


#mandatory
$(OBJS_FOLDER)/%$(OBJ_EXT): $(SRCS_FOLDER)/%$(SRC_EXT)
	@mkdir -p $(OBJS_FOLDER)
	@$(COMP) $(COMP_FLAG) $^ -o $@
	@echo "$^ : [OK]"

#for lib
$(NAME): $(OBJS_FILES)
	@$(AR) $(AR_FLAG) $@ $^
	@echo "$@ : [READY]"

#bonus
$(OBJS_FOLDER)/%$(OBJ_EXT): $(SRCS_BONUS_FOLDER)/%$(SRC_EXT)
	@mkdir -p $(OBJS_FOLDER)
	@$(COMP) $(COMP_FLAG) $< -o $@
	@echo "$< : [OK]"

bonus: $(NAME) $(OBJS_FILES_BONUS)
	@$(AR) $(AR_FLAG) $(NAME) $(OBJS_FILES_BONUS)
	@echo "$(NAME) : [BONUS READY]"

#for link
# $(NAME): $(OBJS_FILES)
# 	@$(LINKER) $(LINKER_FLAG) $< -o $@
# 	@echo "$@ : [READY]"

all: re bonus main test

re: fclean $(NAME)

main_mandatory:
	@$(COMP_C) $(COMP_C_FLAG) $(MAIN_M) ./$(NAME) -o $(EXE_M)
	@echo "$(EXE_M) : [OK]"

main_bonus:
	@$(COMP_C) $(COMP_C_FLAG) $(MAIN_B) ./$(NAME) -o $(EXE_B)
	@echo "$(EXE_B) : [OK]"

test_mandatory: re main_mandatory
	@echo "[START] $(EXE_M)"
	@echo " "
	@./$(EXE_M) $(TEST_ARGS)

test_bonus: re main_bonus
	@echo "[START] $(EXE_B)"
	@echo " "
	@./$(EXE_B) $(TEST_ARGS)

clean:
	@rm -rf $(OBJS_FOLDER)
	@clear
	@echo "[OBJ DELETED]"

fclean: clean
	@rm -rf $(NAME)
	@rm -rf $(EXE_M)
	@rm -rf $(EXE_B)
	@echo "[EXE DELETED]"

.PHONY: all re main test clean fclean bonus