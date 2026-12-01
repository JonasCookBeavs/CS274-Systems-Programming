llisttest: llist.o llisttest.o
	g++ -Wall -Wextra -o $@ $^

llist.o: llist.cpp llist.h 
	g++ -Wall -Wextra -c -o $@ $<

llisttest.o: llisttest.cpp llist.h
	g++ -Wall -Wextra -c -o $@ $<