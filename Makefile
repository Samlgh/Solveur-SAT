CC = gcc -O2 # -g -fno-omit-frame-pointer -fsanitize=address
CFLAGS = -W -Wall
LDFLAGS = -lm

all: sat_q1 sat_q2 sat_q3 sat_q4 sat_q5

sat_q1: sat_q1.c
	$(CC) $(CFLAGS) sat_q1.c -o sat_q1 $(LDFLAGS)

sat_q2: sat_q2.c
	$(CC) $(CFLAGS) sat_q2.c -o sat_q2 $(LDFLAGS)

sat_q3: sat_q3.c
	$(CC) $(CFLAGS) sat_q3.c -o sat_q3 $(LDFLAGS)

sat_q4: sat_q4.c
	$(CC) $(CFLAGS) sat_q4.c -o sat_q4 $(LDFLAGS)

sat_q5: sat_q5.c
	$(CC) $(CFLAGS) sat_q5.c -o sat_q5 $(LDFLAGS)

clean:
	rm -f sat_q1 sat_q2 sat_q3 sat_q4 sat_q5 *.o psm

