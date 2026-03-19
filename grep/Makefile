CFLAGS= -std=gnu11 -Wall -Werror -Wextra

s21_grep: clean grep

all: s21_grep

grep: 
	gcc $(CFLAGS) ./procfile3.c ./procfile2.c ./procfile1.c ./pattern.c ./models.c ./grep.c -o ./s21_grep

clean:
	rm -rf ./s21_grep	

rebuild: clean grep

test_all: test_grep_i test_grep_c test_grep_l test_grep_n test_noflag test_grep_v test_grep_f test_grep_h test_grep_s

test_grep:
	./s21_grep -e "empty" -e "tab" 3 2 -n


test_grep_i:
	echo " "
	echo "		-i	case ignore"
	./s21_grep -e empty -e tab -i test/3 test/2 > s21_grep_res
	grep -e empty -e tab -i test/3 test/2 > grep_res
	diff -s grep_res s21_grep_res

test_grep_c:
	echo " "
	echo "		-c	count matching lines"
	./s21_grep -e empty -e tab -c test/3 test/2 > s21_grep_res
	grep -e empty -e tab -c test/3 test/2 > grep_res
	diff -s grep_res s21_grep_res	

test_grep_l:
	echo " "
	echo "		-l	matching files"
	./s21_grep -e empty -e tab -l test/3 test/2 > s21_grep_res
	grep -e empty -e tab -l test/3 test/2 > grep_res
	diff -s grep_res s21_grep_res		

test_grep_n:
	echo " "
	echo "		-n	number row from file"
	./s21_grep -e empty -e tab -n test/3 test/2 > s21_grep_res
	grep -e empty -e tab -n test/3 test/2 > grep_res
	diff -s grep_res s21_grep_res	

test_grep_v:
	echo " "
	echo "		-v	inversion"
	./s21_grep -e empty -e tab -v test/3 test/2 > s21_grep_res
	grep -e empty -e tab -v test/3 test/2 > grep_res
	diff -s grep_res s21_grep_res			

test_grep_f:
	echo " "
	echo "		-f	pattern from file"
	./s21_grep -f test/samples.txt test/3 > s21_grep_res
	grep -f test/samples.txt test/3 > grep_res
	diff -s grep_res s21_grep_res

test_noflag:
	echo " "
	echo "		no flags"
	./s21_grep tab test/3 test/2 > s21_grep_res
	grep tab test/3 test/2 > grep_res
	diff -s grep_res s21_grep_res		

test_grep_s:
	echo " "
	echo "		-s	ignor error message"
	echo " "
	echo "	without -s"
	./s21_grep -e empty nofile.txt
	echo " "
	echo "	with -s"
	./s21_grep -e empty -s nofile.txt

test_grep_h:
	echo " "
	echo "		-h	ignore file name"
	./s21_grep -e empty -e tab -h test/3 test/2 > s21_grep_res
	grep -e empty -e tab -h test/3 test/2 > grep_res
	diff -s grep_res s21_grep_res

test_logic:
	cppcheck --enable=all --suppress=missingIncludeSystem grep.c
	cppcheck --enable=all --suppress=missingIncludeSystem models.c
	cppcheck --enable=all --suppress=missingIncludeSystem procfile1.c
	cppcheck --enable=all --suppress=missingIncludeSystem procfile2.c
	cppcheck --enable=all --suppress=missingIncludeSystem procfile3.c
	cppcheck --enable=all --suppress=missingIncludeSystem pattern.c
