
double calc_q(double x);
int check_state(double q, double q0, double delta_q);
int parse_line(char* line, double* x);
int read_int(void);
int ask_double(double* value);
void print_menu(char* filename, double q0, double delta_q, int show_all);
void process_file(char* filename, double q0, double delta_q, int show_all);
