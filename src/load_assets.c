#include "load_assets.h"

static size_t get_file_size(FILE *file) {
	fseek(file, 0, SEEK_END);
	size_t size = ftell(file);
	rewind(file);
	return size;
}

char *read_file_data(const char *path) {
	FILE *file = fopen(path, "rb");
	if (file == NULL) {
		perror("fopen");
		return NULL;
	}

	size_t file_size = get_file_size(file);
	char *file_data = malloc(file_size + 1);
	if (file_data == NULL) {
		perror("malloc");
		fclose(file);
		return NULL;
	}

	size_t bytes_read = fread(file_data, 1, file_size, file);
	if (bytes_read != file_size) {
		perror("fread");
		free(file_data);
		fclose(file);
		return NULL;
	}

	file_data[file_size] = '\0';
	fclose(file);
	return file_data;
}
