#ifndef MONITORING_H
#define MONITORING_H

#include <stdio.h>

#define MAX_N 100
#define MAX_NAME_LEN 128
#define MAX_LINE_LEN 128
#define DEFAULT_FILE "data.txt"

#define COEFF_A 1.5
#define COEFF_B 5.0
#define COEFF_C 30.0
#define COEFF_D 0.6
#define COEFF_E 70.0

#define LIMIT_LOW 50.0
#define LIMIT_MAX 100.0
#define DEFAULT_Q0 100.0

int read_line(FILE* in, char* line, int size);
int read_data(int* n, double x[], double* q0);
double calc_Q(double X);
int check_control(double Q_i, double Q0);
const char* get_state(double Q_i, double Q0);
void run_manual(void);
void run_file_stream(const char filename[], double q0, int only_below);

#endif
