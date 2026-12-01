#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "tree.h"
#include "file_io.h"

#define DATA_FILE "data_stromu.txt"
#define EXPORT_FILE "strom_vizualizace.txt"

static int nacti_cislo(const char* text) {
    int cislo;
    char konec;
    while (1) {
        printf("%s", text);
        if (scanf("%d%c", &cislo, &konec) == 2 && konec == '\n') {
            return cislo;
        }
        printf("Spatny vstup, zadej cele cislo.\n");
        while (getchar() != '\n');
    }
}

static void vypis_menu(void) {
    printf("\n--- BINARNI STROM ---\n");
    printf("1. Vlozit cislo\n");
    printf("2. Smazat cislo\n");
    printf("3. Najit cislo\n");
    printf("4. Vykreslit strom\n");
    printf("5. Ulozit obrazek stromu do souboru\n");
    printf("6. Nacist data ze souboru\n");
    printf("7. Ulozit data do souboru\n");
    printf("8. Vyvazit strom a vypsat vzestupne\n");
    printf("0. Konec\n");
}

int main(void) {
    Node* root = NULL;
    bool nacteno = false;

    root = load_tree_from_file(DATA_FILE, &nacteno);
    if (nacteno) {
        printf("Data nactena ze souboru %s\n", DATA_FILE);
    } else {
        printf("Soubor %s nenalezen, zacinam s prazdnym stromem.\n", DATA_FILE);
    }

    int volba;
    bool bezi = true;

    while (bezi) {
        vypis_menu();
        volba = nacti_cislo("Volba: ");
        printf("\n");

        switch (volba) {
            case 1: {
                int cislo = nacti_cislo("Zadej cislo k vlozeni: ");
                bool vlozeno = false;
                root = insert_node(root, cislo, &vlozeno);
                if (vlozeno) {
                    printf("Vlozeno.\n");
                } else {
                    printf("Cislo uz ve stromu je.\n");
                }
                break;
            }
            case 2: {
                if (root == NULL) {
                    printf("Strom je prazdny.\n");
                    break;
                }
                int cislo = nacti_cislo("Zadej cislo ke smazani: ");
                bool smazano = false;
                root = delete_node(root, cislo, &smazano);
                if (smazano) {
                    printf("Smazano.\n");
                } else {
                    printf("Cislo ve stromu neni.\n");
                }
                break;
            }
            case 3: {
                int cislo = nacti_cislo("Hledane cislo: ");
                if (search_node(root, cislo) != NULL) {
                    printf("Cislo %d tam je.\n", cislo);
                } else {
                    printf("Cislo %d tam neni.\n", cislo);
                }
                break;
            }
            case 4: {
                print_tree_visual(root, stdout);
                break;
            }
            case 5: {
                if (export_tree_visual_to_file(root, EXPORT_FILE)) {
                    printf("Ulozeno do %s\n", EXPORT_FILE);
                } else {
                    printf("Nepodarilo se ulozit.\n");
                }
                break;
            }
            case 6: {
                free_tree(root);
                root = load_tree_from_file(DATA_FILE, &nacteno);
                if (nacteno) {
                    printf("Nacteno ze souboru %s\n", DATA_FILE);
                } else {
                    printf("Chyba pri nacitani souboru.\n");
                }
                break;
            }
            case 7: {
                if (save_tree_to_file(root, DATA_FILE)) {
                    printf("Ulozeno do %s\n", DATA_FILE);
                } else {
                    printf("Chyba pri ukladani.\n");
                }
                break;
            }
            case 8: {
                if (root == NULL) {
                    printf("Strom je prazdny.\n");
                    break;
                }
                root = balance_tree(root);
                printf("Strom je vyvazeny.\n");
                printf("Serazene hodnoty: ");
                print_inorder(root);
                printf("\n\n");
                print_tree_visual(root, stdout);
                break;
            }
            case 0: {
                save_tree_to_file(root, DATA_FILE);
                bezi = false;
                break;
            }
            default:
                printf("Neplatna volba.\n");
                break;
        }
    }

    free_tree(root);
    return 0;
}