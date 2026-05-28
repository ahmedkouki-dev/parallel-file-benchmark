#ifndef FILE_PROCESSOR_H
#define FILE_PROCESSOR_H
 
typedef struct {
    long lines;
    long words;
    long characters;
} FileStats;
 
void stats_init(FileStats *stats);
int process_file_sequential(const char *file_path, FileStats *stats);
void stats_print(const FileStats *stats);
 
#endif
