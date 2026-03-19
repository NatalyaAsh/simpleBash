CFLAGS= -std=gnu11 -Wall -Werror -Wextra

s21_cat: clean cat

all: s21_cat

cat: 
	gcc $(CFLAGS) ./procfile.c ./models.c ./cat.c -o ./s21_cat

clean:
	rm -rf ./s21_cat	

test_logic:
	cppcheck --enable=all --suppress=missingIncludeSystem cat.c
	cppcheck --enable=all --suppress=missingIncludeSystem models.c
	cppcheck --enable=all --suppress=missingIncludeSystem procfile.c

test:
	./s21_cat -v test_directory/tests/test_276.1 test_directory/tests/empty test_directory/tests/test_276.2 test_directory/tests/linefeed test_directory/tests/test_276.3 test_directory/tests/test_276.4
	cat -v test_directory/tests/test_276.1 test_directory/tests/empty test_directory/tests/test_276.2 test_directory/tests/linefeed test_directory/tests/test_276.3 test_directory/tests/test_276.4

test_cat:
	./s21_cat -s test/3 test/2 test/1 test/3 > s21_res
	cat -s test/3 test/2 test/1 test/3 > cat_res
	diff -s cat_res s21_res

test_cat_b:
	echo "		-b"
	./s21_cat -b test/3 test/2 test/1 test/4 > s21_res
	cat -b test/3 test/2 test/1 test/4 > cat_res
	diff -s cat_res s21_res
	./s21_cat --number-nonblank test/3 test/2 test/1 test/4 > s21_res
	cat -b test/3 test/2 test/1 test/4 > cat_res
	diff -s cat_res s21_res	

test_cat_e:
	echo "		-e"
	./s21_cat -e test/3 test/invis > s21_res
	cat -e test/3 test/invis > cat_res
	diff -s cat_res s21_res

test_cat_n:
	echo "		-n"
	./s21_cat -n test/3 test/2 test/1 test/4 > s21_res
	cat -n test/3 test/2 test/1 test/4 > cat_res
	diff -s cat_res s21_res
	./s21_cat --number test/3 test/2 test/1 test/4 > s21_res
	cat -n test/3 test/2 test/1 test/4 > cat_res
	diff -s cat_res s21_res	

test_cat_s:
	echo "		-s"
	./s21_cat -s test/11 test/1 test/22 test/5 test/33 test/44 > s21_res
	cat -s test/11 test/1 test/22 test/5 test/33 test/44 > cat_res
	diff -s cat_res s21_res
	./s21_cat --squeeze-blank test/11 test/1 test/22 test/5 test/33 test/44 > s21_res
	cat -s test/11 test/1 test/22 test/5 test/33 test/44 > cat_res
	diff -s cat_res s21_res	

test_cat_t:
	echo "		-t"
	./s21_cat -t test/3 test/invis > s21_res
	cat -t test/3 test/invis > cat_res
	diff -s cat_res s21_res

test_no_flags:
	echo "		no flags"
	./s21_cat test/11 test/1 test/22 test/5 test/33 test/44 > s21_res
	cat test/11 test/1 test/22 test/5 test/33 test/44 > cat_res
	diff -s cat_res s21_res	
	
test_all: test_cat_b test_cat_n test_cat_s test_cat_t test_cat_e test_no_flags
