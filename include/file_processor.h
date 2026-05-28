
#ifndef FILE_PROCESSOR_H

#define FILE_PROCESSOR_H
 
typedef struct {

    long lines;

    long words;

    long characters;

} FileStats;
 
void stats_init(FileStats *stats);

void stats_add(FileStats *dest, const FileStats *src);
 
int process_file_sequential(const char *file_path, FileStats *stats);

int process_file_line_range(const char *file_path, long start_line, long end_line, FileStats *stats);

long count_total_lines(const char *file_path);
 
void stats_print(const FileStats *stats);
 
#endif

