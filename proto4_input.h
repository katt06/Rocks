/* Kate Tang */

bool add_rock(struct Sim *sim, const struct Rock *rock);
void clear_comment(FILE *fp);
int main(void) ;
bool read_a_rock(FILE *fp, struct Rock *rock);
bool read_and_add_rock(FILE *fp, struct Sim *sim);
