/* Kate Tang */

void clear_comment(FILE *fp);
int master_input(FILE *fp, double rock[]);
bool read_a_rock(FILE *fp, const struct Rock *rock);
int read_all_rocks(FILE *fp, int count, struct Rock *rock);
unsigned int read_bits(FILE *fp);
