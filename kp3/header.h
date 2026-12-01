#define STATE_NORMAL   0
#define STATE_WARNING  1

#define LINE_OK     0
#define LINE_EMPTY  1
#define LINE_BAD    2
#define LINE_RANGE  3

#define N           70
#define X_MIN       1.0
#define X_MAX       8.0
#define SIZE        100

double calc_q(double x);
int check_state(double q, double q0, double delta_q);
int parse_line(char* line, double* x);
int read_int(void);
int ask_double(double* value);
void print_menu(char* filename, double q0, double delta_q, int show_all);
void process_file(char* filename, double q0, double delta_q, int show_all);

#endif
