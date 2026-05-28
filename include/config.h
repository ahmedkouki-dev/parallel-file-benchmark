
#ifndef CONFIG_H

#define CONFIG_H
 
#define MAX_PATH_LENGTH 256

#define MAX_MODE_LENGTH 32
 
typedef struct {

    char input_file[MAX_PATH_LENGTH];

    char mode[MAX_MODE_LENGTH];

    int process_count;

    int thread_count;

} Config;
 
void config_init(Config *config);

int config_parse(Config *config, int argc, char *argv[]);

void config_print(const Config *config);

void config_print_usage(const char *program_name);
 
#endif

