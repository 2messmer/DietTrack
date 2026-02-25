/* DietTrack: Daily Calorie Tracker

Langue : Anglais
Domaine : Médical
Utilité : Aider les patients à suivre leur régime alimentaire quotidien en enregistrant les repas et en fournissant des résumés caloriques.

Fonctionnalité :
- Permet aux utilisateurs d'ajouter des repas avec leur nom et leur contenu calorique.
- Affiche un résumé des repas enregistrés et le total des calories consommées.
- Fournit des conseils basés sur l'apport calorique total (sous, dans ou au-dessus de la plage recommandée).
*/

#include <stdio.h>
#include <string.h>

#define MAX_MEALS 10
#define NAME_LEN 50

typedef struct
{
    char name[NAME_LEN];
    int calories;
} Meal;

void addMeal(Meal meals[], int *count)
{
    if (*count >= MAX_MEALS)
    {
        printf("❌ Maximum number of meals reached.\n");
        return;
    }

    printf("Enter meal name: ");
    fgets(meals[*count].name, NAME_LEN, stdin);
    meals[*count].name[strcspn(meals[*count].name, "\n")] = 0;

    printf("Enter calorie count: ");
    scanf("%d", &meals[*count].calories);
    getchar(); // clear newline

    (*count)++;
    printf("✅ Meal added!\n");
}

void showSummary(Meal meals[], int count)
{
    int total = 0;

    if (count == 0)
    {
        printf("⚠ No meals recorded yet.\n");
        return;
    }

    printf("\n=== Today's Meals ===\n");
    for (int i = 0; i < count; i++)
    {
        printf("%d. %s — %d cal\n", i + 1, meals[i].name, meals[i].calories);
        total += meals[i].calories;
    }

    printf("--------------------------\n");
    printf("Total calories: %d cal\n", total);
    if (total < 2000)
        printf("🟢 Below recommended daily intake.\n");
    else if (total <= 2500)
        printf("🟡 Within healthy range.\n");
    else
        printf("🔴 Above recommended intake!\n");
}

int main()
{
    Meal meals[MAX_MEALS];
    int count = 0, choice;

    while (1)
    {
        printf("\n=== DietTrack: Daily Calorie Tracker ===\n");
        printf("1. Add meal\n");
        printf("2. Show summary\n");
        printf("3. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        getchar(); // clear newline

        if (choice == 1)
        {
            addMeal(meals, &count);
        }
        else if (choice == 2)
        {
            showSummary(meals, count);
        }
        else if (choice == 3)
        {
            printf("Goodbye!\n");
            break;
        }
        else
        {
            printf("❌ Invalid choice.\n");
        }
    }

    return 0;
}
