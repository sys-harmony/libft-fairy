#include "libft_fairy.h"

/*
 * Run under Valgrind: any leak, invalid access or use of an uninitialised
 * value fails. Every allocating function of Part 1 and 2 runs once normally,
 * then with each of its mallocs failing in turn: what it allocated before
 * must be freed. The strings are malloc'd: Valgrind sees a read past the end
 * of a block, not of a literal. The lists are in leak_tests_lists.c, so that a
 * function missing in one part does not stop the other from being checked.
 */

static void	free_split(void *p) {
	char	**words = p;

	for (size_t i = 0; words && words[i]; i++)
		free(words[i]);
	free(words);
}

/* Not ft_toupper: this file must not depend on another function. */
static char	upper(unsigned int i, char c) {
	(void)i;
	return c >= 'a' && c <= 'z' ? c - 'a' + 'A' : c;
}

int	main(void) {
	char	*words = strdup("  Hello World  Test 42 ");
	char	*blank = strdup("    ");
	char	*empty = strdup("");

	EACH_FAILING(ft_calloc(10, sizeof(int)), free);
	EACH_FAILING(ft_strdup(words), free);
	EACH_FAILING(ft_substr(words, 0, 5), free);
	EACH_FAILING(ft_substr(words, 15, 50), free);
	EACH_FAILING(ft_substr(words, 100, 5), free);
	EACH_FAILING(ft_strjoin(words, blank), free);
	EACH_FAILING(ft_strtrim(words, " "), free);
	EACH_FAILING(ft_strtrim(blank, " "), free);
	EACH_FAILING(ft_split(words, ' '), free_split);
	EACH_FAILING(ft_split(blank, ' '), free_split);
	EACH_FAILING(ft_split(empty, ' '), free_split);
	EACH_FAILING(ft_itoa(INT_MIN), free);
	EACH_FAILING(ft_itoa(0), free);
	EACH_FAILING(ft_strmapi(words, upper), free);
	free(words);
	free(blank);
	free(empty);
	return 0;
}
