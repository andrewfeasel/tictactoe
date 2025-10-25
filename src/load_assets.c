#include "load_assets.h"

static size_t get_file_size(FILE *file) {
	fseek(file, 0, SEEK_END);
	size_t size = ftell(file);
	rewind(file);
	return size;
}

char *read_file_data(const char *path) {
	FILE *file = fopen(path, "rb");
	if(ferror(file)) {
		perror("fopen");
		return NULL;
	}

	size_t file_size = get_file_size(file);
	char *file_data = malloc(file_size);
	if(file_data == NULL) {
		perror("fopen");
		return NULL;
	}

	fread(file_data, 1, file_size, file);
	fclose(file);
	return file_data;
}
