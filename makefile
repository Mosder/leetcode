%:
	find . | grep `printf %04d-*\.c $@` | xargs gcc -o $@

.PHONY: clean
clean:
	rm ?
