 #include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

// هيكل لتنظيم الأسئلة
typedef struct {
    char question[100];
    char options[100];
    char correct;
} Question;

void help();
void show_record();
void reset_score();
void edit_score(float score, char name[20]);
void start_game();

int main() {
    char choice;
    while (1) {
        printf("\n\t-------------------------------------\n\t   * WHO WANTS TO BE A MILLIONAIRE *\n\t-------------------------------------");
        printf("\n 1. Start Game\n 2. View High Score\n 3. Reset Score\n 4. Help\n 5. Quit\n\n Select: ");
        scanf(" %c", &choice);

        switch (choice) {
            case '1': start_game(); break;
            case '2': show_record(); break;
            case '3': reset_score(); break;
            case '4': help(); break;
            case '5': exit(0);
            default: printf("\nInvalid selection!\n");
        }
    }
    return 0;
}

void start_game() {
    char name[20], answer;
    int count = 0;
    float prize = 0;

    printf("\n Enter your name: ");
    scanf("%s", name);

    // مرحلة الـ Warm-up باستخدام مصفوفة بسيطة
    Question warmup[3] = {
        {"What is the capital of France?", "A. London B. Paris C. Madrid D. Rome", 'B'},
        {"Which planet is the Red Planet?", "A. Mars B. Jupiter C. Venus D. Saturn", 'A'},
        {"How many sides does a triangle have?", "A. 4 B. 5 C. 3 D. 6", 'C'}
    };

    printf("\n--- WARM-UP ROUND ---");
    for(int i=0; i<3; i++) {
        printf("\n%d. %s\n%s\nAnswer: ", i+1, warmup[i].question, warmup[i].options);
        scanf(" %c", &answer);
        if (toupper(answer) == warmup[i].correct) count++;
    }

    if (count < 2) {
        printf("\nSorry, you didn't pass. Try again!\n");
        return;
    }

    // مرحلة التحدي (Challenge Round)
    Question challenge[10] = {
        {"Who invented the lightbulb?", "A. Edison B. Tesla C. Newton D. Da Vinci", 'A'},
        {"What is the largest ocean?", "A. Atlantic B. Indian C. Pacific D. Arctic", 'C'},
        {"How many teeth does an adult have?", "A. 28 B. 32 C. 30 D. 34", 'B'},
        {"In which continent is Egypt?", "A. Asia B. Europe C. Africa D. America", 'C'},
        {"Chemical symbol for water?", "A. CO2 B. O2 C. H2O D. NaCl", 'C'},
        {"Fastest land animal?", "A. Tiger B. Cheetah C. Lion D. Gazelle", 'B'},
        {"Who wrote 'Hamlet'?", "A. Shakespeare B. Dickens C. Hemingway D. Twain", 'A'},
        {"Capital of Japan?", "A. Seoul B. Tokyo C. Beijing D. Bangkok", 'B'},
        {"How many continents are there?", "A. 5 B. 6 C. 7 D. 8", 'C'},
        {"Currency used in USA?", "A. Dollar B. Euro C. Pound D. Yen", 'A'}
    };

    printf("\n*** CONGRATULATIONS! QUALIFIED FOR CHALLENGE ***\n");
    for (int i = 0; i < 10; i++) {
        printf("\nQ%d: %s\n%s\nAnswer: ", i+1, challenge[i].question, challenge[i].options);
        scanf(" %c", &answer);

        if (toupper(answer) == challenge[i].correct) {
            prize += 100000;
            printf("Correct! Current Prize: $%.0f\n", prize);
        } else {
            printf("Wrong! The correct answer was %c\n", challenge[i].correct);
            break;
        }
    }

    if (prize >= 1000000) printf("\n*** JACKPOT! YOU ARE A MILLIONAIRE! ***\n");
    edit_score(prize, name);
}

// الدوال المساعدة (بقيت كما هي مع اختصارات بسيطة)
void edit_score(float score, char name[20]) {
    FILE *f = fopen("score.txt", "w");
    if (f) { fprintf(f, "%s %.0f", name, score); fclose(f); }
    printf("\nScore saved.\n");
}

void show_record() {
    char name[20]; float score;
    FILE *f = fopen("score.txt", "r");
    if (!f) { printf("\nNo records found.\n"); return; }
    fscanf(f, "%s %f", name, &score);
    printf("\nHigh Score: [%s] - $%.0f\n", name, score);
    fclose(f);
}

void reset_score() {
    FILE *f = fopen("score.txt", "w");
    if (f) { fprintf(f, "No_One 0"); fclose(f); printf("\nReset successful!\n"); }
}

void help() {
    printf("\n--- RULES ---\n1. Pass 2/3 in Warm-up.\n2. 10 questions, $100k each.\n3. One wrong answer = Game Over.\n");
}
