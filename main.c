#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Budget {
    int budget;
    int year;
    char *title;
    char *titletype;
    char *top250;
};

struct Name {
    char **genre;
    int genre_count;
    char *title;
    char **directors;
    int director_count;
    char *mustsee;
    double rating;
    double score;
    char *url;
};

void printMenu();
char** split_string(const char* str, const char* delim, int* count);
void insert_movie_sorted(struct Budget** budget_array, struct Name** name_array, int* count, int* capacity, struct Budget new_budget, struct Name new_name);
void read_movie_file(const char* filename, struct Budget** budget_array, struct Name** name_array, int* count);
void list_budget_array(const struct Budget* budget_array, int count);
void list_name_array(const struct Name* name_array, int count);
void list_genres(const struct Name* name_array, int count);
void list_movies_by_year(const struct Budget* budget_array, int count);
void list_movies_by_score(const struct Budget* budget_array, const struct Name* name_array, int count);
void show_single_movie_info(const struct Budget* budget_array, const struct Name* name_array, int count);
void frequency_of_genres(const struct Name* name_array, int count);
void free_memory(struct Budget* budget_array, struct Name* name_array, int count);
char* get_next_token(char** ptr_to_line);


int main() {
    struct Budget* budget_array = NULL;
    struct Name* name_array = NULL;
    int movie_count = 0;

    read_movie_file("movie.txt", &budget_array, &name_array, &movie_count);

    int choice;
    do {
        printMenu();
        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Please enter a number.\n");
            while (getchar() != '\n'); 
            choice = 0;
        }

        switch (choice) {
            case 1:
                list_budget_array(budget_array, movie_count);
                break;
            case 2:
                list_name_array(name_array, movie_count);
                break;
            case 3:
                list_genres(name_array, movie_count);
                break;
            case 4:
                list_movies_by_year(budget_array, movie_count);
                break;
            case 5:
                list_movies_by_score(budget_array, name_array, movie_count);
                break;
            case 6:
                show_single_movie_info(budget_array, name_array, movie_count);
                break;
            case 7:
                frequency_of_genres(name_array, movie_count);
                break;
            case 8:
                printf("Exiting program...\n");
                break;
            default:
                printf("\nInvalid selection! Please enter a value between 1 and 8.\n");
                break;
        }
        if (choice != 8) {
             printf("\nPress Enter to return to the menu...");
             while (getchar() != '\n');
             getchar();
        }

    } while (choice != 8);

    free_memory(budget_array, name_array, movie_count);

    return 0;
}

void printMenu() {
    printf("\n--- Movie Database Menu ---\n");
    printf("1. List budget array\n");
    printf("2. List name array\n");
    printf("3. List all genres\n");
    printf("4. List movies by year\n");
    printf("5. List movies by score\n");
    printf("6. Show all information of a single movie\n");
    printf("7. Show frequency of genres\n");
    printf("8. Exit\n");
    printf("Please make your selection (1-8): ");
}

char** split_string(const char* str, const char* delim, int* count) {
    char* str_copy;
    char* token;
    int temp_count = 0;
    char** result;
    int i = 0;
    char *end;

    if (str == NULL || strlen(str) == 0 || isspace((unsigned char)str[0])) {
        *count = 0;
        return NULL;
    }

    str_copy = strdup(str);
    
    token = strtok(str_copy, delim);
    while (token != NULL) {
        temp_count++;
        token = strtok(NULL, delim);
    }
    free(str_copy);

    *count = temp_count;
    if (*count == 0) {
        return NULL;
    }

    result = (char**)malloc(sizeof(char*) * (*count));
    
    str_copy = strdup(str);
    token = strtok(str_copy, delim);
    
    while (token != NULL) {
        while (isspace((unsigned char)*token)) token++;
        end = token + strlen(token) - 1;
        while (end > token && isspace((unsigned char)*end)) end--;
        *(end + 1) = '\0';
        
        result[i++] = strdup(token);
        token = strtok(NULL, delim);
    }
    free(str_copy);

    return result;
}

void insert_movie_sorted(struct Budget** budget_array, struct Name** name_array, int* count, int* capacity, struct Budget new_budget, struct Name new_name) {
    int i;
    if (*count == *capacity) {
        *capacity = (*capacity == 0) ? 10 : *capacity * 2;
        *budget_array = (struct Budget*)realloc(*budget_array, sizeof(struct Budget) * (*capacity));
        *name_array = (struct Name*)realloc(*name_array, sizeof(struct Name) * (*capacity));
        if (!*budget_array || !*name_array) {
            printf("Memory allocation error!");
            exit(1);
        }
    }

    i = *count - 1;
    while (i >= 0 && ((*budget_array)[i].year < new_budget.year || 
           ((*budget_array)[i].year == new_budget.year && (*budget_array)[i].budget < new_budget.budget))) {
        (*budget_array)[i + 1] = (*budget_array)[i];
        (*name_array)[i + 1] = (*name_array)[i];
        i--;
    }

    (*budget_array)[i + 1] = new_budget;
    (*name_array)[i + 1] = new_name;
    (*count)++;
}

char* get_next_token(char** ptr_to_line) {
    char* start;
    char* end;
    
    if (*ptr_to_line == NULL || **ptr_to_line == '\0') {
        return NULL;
    }

    start = *ptr_to_line;
    end = strchr(start, ';');

    if (end != NULL) {
        *end = '\0';
        *ptr_to_line = end + 1;
    } else {
        *ptr_to_line = NULL;
    }
    return start;
}

void read_movie_file(const char* filename, struct Budget** budget_array, struct Name** name_array, int* count) {
    FILE* file = fopen(filename, "r");
    char line[2048];
    int capacity = 0;
    char* token;
    char* line_ptr;
    char* line_copy;

    if (!file) {
        perror("Could not open file");
        exit(1);
    }

    fgets(line, sizeof(line), file);

    while (fgets(line, sizeof(line), file)) {
        struct Budget new_budget;
        struct Name new_name;

        line[strcspn(line, "\r\n")] = 0;
        
        line_copy = strdup(line);
        line_ptr = line_copy;

        token = get_next_token(&line_ptr);
        new_budget.budget = (token && strlen(token) > 0) ? atoi(token) : 0;

        token = get_next_token(&line_ptr);
        new_budget.title = (token && strlen(token) > 0) ? strdup(token) : strdup("NOT AVAILABLE");
        new_name.title = (token && strlen(token) > 0) ? strdup(token) : strdup("NOT AVAILABLE");
        
        token = get_next_token(&line_ptr);
        new_budget.titletype = (token && strlen(token) > 0) ? strdup(token) : strdup("NOT AVAILABLE");

        token = get_next_token(&line_ptr);
        new_name.directors = split_string(token, ",", &new_name.director_count);

        token = get_next_token(&line_ptr);
        new_name.rating = (token && strlen(token) > 0) ? atof(token) : 0.0;
        
        get_next_token(&line_ptr);

        token = get_next_token(&line_ptr);
        new_budget.year = (token && strlen(token) > 0) ? atoi(token) : 0;

        token = get_next_token(&line_ptr);
        new_name.genre = split_string(token, ",", &new_name.genre_count);

        token = get_next_token(&line_ptr);
        new_name.score = (token && strlen(token) > 0) ? atof(token) : 0.0;

        token = get_next_token(&line_ptr);
        new_budget.top250 = (token && strlen(token) > 0) ? strdup(token) : strdup(" ");

        token = get_next_token(&line_ptr);
        new_name.mustsee = (token && strlen(token) > 0) ? strdup(token) : strdup(" ");

        token = get_next_token(&line_ptr);
        new_name.url = (token && strlen(token) > 0) ? strdup(token) : strdup("NOT AVAILABLE");
        
        free(line_copy);

        insert_movie_sorted(budget_array, name_array, count, &capacity, new_budget, new_name);
    }

    fclose(file);
    printf("%d movies loaded successfully.\n", *count);
}


void list_budget_array(const struct Budget* budget_array, int count) {
    int i;
    printf("\n--- BUDGET ARRAY LIST (Total %d movies) ---\n", count);
    printf("%-12s | %-5s | %-50s | %-15s | %-10s\n", "Budget", "Year", "Title", "Title Type", "Top 250");
    printf("--------------------------------------------------------------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%-12d | ", budget_array[i].budget);
        if (budget_array[i].year == 0) {
            printf("%-5s | ", "N/A");
        } else {
            printf("%-5d | ", budget_array[i].year);
        }
        printf("%-50.50s | %-15.15s | %-10s\n",
               budget_array[i].title,
               budget_array[i].titletype,
               (strcmp(budget_array[i].top250, "Y") == 0 ? "Yes" : "No"));
    }
}

void list_name_array(const struct Name* name_array, int count) {
    int i, j;
    printf("\n--- NAME ARRAY LIST (Total %d movies) ---\n", count);
    for (i = 0; i < count; i++) {
        printf("Movie #%d: %s\n", i + 1, name_array[i].title);
        printf("  Rating/Score: %.1f / %.0f\n", name_array[i].rating, name_array[i].score);
        printf("  Must See: %s\n", (strcmp(name_array[i].mustsee, "Y") == 0 ? "Yes" : "No"));
        printf("  URL: %s\n", name_array[i].url);
        printf("  Genres: ");
        for (j = 0; j < name_array[i].genre_count; j++) {
            printf("%s%s", name_array[i].genre[j], (j == name_array[i].genre_count - 1) ? "" : ", ");
        }
        printf("\n");
        printf("  Directors: ");
        for (j = 0; j < name_array[i].director_count; j++) {
            printf("%s%s", name_array[i].directors[j], (j == name_array[i].director_count - 1) ? "" : ", ");
        }
        printf("\n--------------------------------------------------\n");
    }
}

void list_genres(const struct Name* name_array, int count) {
    char** unique_genres = NULL;
    int unique_count = 0;
    int capacity = 0;
    int i, j, k;

    for (i = 0; i < count; i++) {
        for (j = 0; j < name_array[i].genre_count; j++) {
            int found = 0;
            for (k = 0; k < unique_count; k++) {
                if (strcmp(unique_genres[k], name_array[i].genre[j]) == 0) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (unique_count == capacity) {
                    capacity = (capacity == 0) ? 10 : capacity * 2;
                    unique_genres = (char**)realloc(unique_genres, sizeof(char*) * capacity);
                }
                unique_genres[unique_count++] = strdup(name_array[i].genre[j]);
            }
        }
    }

    printf("\n--- ALL UNIQUE MOVIE GENRES ---\n");
    for (i = 0; i < unique_count; i++) {
        printf("%s\n", unique_genres[i]);
        free(unique_genres[i]);
    }
    free(unique_genres);
}


void list_movies_by_year(const struct Budget* budget_array, int count) {
    int year;
    int i;
    int found = 0;

    printf("Please enter a year: ");
    scanf("%d", &year);

    printf("\n--- MOVIES FROM YEAR %d ---\n", year);
    for (i = 0; i < count; i++) {
        if (budget_array[i].year == year) {
            printf("- %s\n", budget_array[i].title);
            found = 1;
        }
    }
    if (!found) {
        printf("No movie found for this year.\n");
    }
}

void list_movies_by_score(const struct Budget* budget_array, const struct Name* name_array, int count) {
    double score;
    int i;
    int found = 0;

    printf("Please enter a score (e.g., 7.5): ");
    scanf("%lf", &score);

    printf("\n--- MOVIES WITH SCORE %.1f AND HIGHER ---\n", score);
    for (i = 0; i < count; i++) {
        if (name_array[i].rating >= score) {
            printf("- %s (Score: %.1f)\n", budget_array[i].title, name_array[i].rating);
            found = 1;
        }
    }
    if (!found) {
        printf("No movie found matching these criteria.\n");
    }
}

void show_single_movie_info(const struct Budget* budget_array, const struct Name* name_array, int count) {
    char title[256];
    int found_index = -1;
    int i, j;

    printf("Please enter the name of the movie you want information for: ");
    while (getchar() != '\n');
    fgets(title, sizeof(title), stdin);
    title[strcspn(title, "\r\n")] = 0;

    for (i = 0; i < count; i++) {
        if (stricmp(budget_array[i].title, title) == 0) {
            found_index = i;
            break;
        }
    }

    if (found_index != -1) {
        printf("\n--- '%s' MOVIE DETAILS ---\n", budget_array[found_index].title);
        
        printf("Budget    : %d\n", budget_array[found_index].budget);
        printf("Year      : ");
        if (budget_array[found_index].year == 0) {
            printf("Not Available\n");
        } else {
            printf("%d\n", budget_array[found_index].year);
        }
        printf("Title Type: %s\n", budget_array[found_index].titletype);
        printf("Top 250   : %s\n", (strcmp(budget_array[found_index].top250, "Y") == 0 ? "Yes" : "No"));
        printf("Rating    : %.1f\n", name_array[found_index].rating);
        printf("Score(Vote): %.0f\n", name_array[found_index].score);
        printf("Must See  : %s\n", (strcmp(name_array[found_index].mustsee, "Y") == 0 ? "Yes" : "No"));
        printf("URL       : %s\n", name_array[found_index].url);
        
        printf("Genres    : ");
        for (j = 0; j < name_array[found_index].genre_count; j++) {
            printf("%s%s", name_array[found_index].genre[j], (j == name_array[found_index].genre_count - 1) ? "" : ", ");
        }
        printf("\n");

        printf("Directors : ");
        for (j = 0; j < name_array[found_index].director_count; j++) {
            printf("%s%s", name_array[found_index].directors[j], (j == name_array[found_index].director_count - 1) ? "" : ", ");
        }
        printf("\n");

    } else {
        printf("'%s' movie not found.\n", title);
    }
}

void frequency_of_genres(const struct Name* name_array, int count) {
    char** unique_genres = NULL;
    int* frequencies = NULL;
    int unique_count = 0;
    int capacity = 0;
    int i, j, k;

    for (i = 0; i < count; i++) {
        for (j = 0; j < name_array[i].genre_count; j++) {
            int found_index = -1;
            for (k = 0; k < unique_count; k++) {
                if (strcmp(unique_genres[k], name_array[i].genre[j]) == 0) {
                    found_index = k;
                    break;
                }
            }
            if (found_index != -1) {
                frequencies[found_index]++;
            } else {
                if (unique_count == capacity) {
                    capacity = (capacity == 0) ? 10 : capacity * 2;
                    unique_genres = (char**)realloc(unique_genres, sizeof(char*) * capacity);
                    frequencies = (int*)realloc(frequencies, sizeof(int) * capacity);
                }
                unique_genres[unique_count] = strdup(name_array[i].genre[j]);
                frequencies[unique_count] = 1;
                unique_count++;
            }
        }
    }

    printf("\n--- FREQUENCY OF MOVIE GENRES ---\n");
    for (i = 0; i < unique_count; i++) {
        printf("%-20s: %d\n", unique_genres[i], frequencies[i]);
        free(unique_genres[i]);
    }
    free(unique_genres);
    free(frequencies);
}

void free_memory(struct Budget* budget_array, struct Name* name_array, int count) {
    int i, j;
    if (!budget_array || !name_array) return;

    for (i = 0; i < count; i++) {
        free(budget_array[i].title);
        free(budget_array[i].titletype);
        free(budget_array[i].top250);

        free(name_array[i].title);
        free(name_array[i].mustsee);
        free(name_array[i].url);

        for (j = 0; j < name_array[i].genre_count; j++) {
            free(name_array[i].genre[j]);
        }
        free(name_array[i].genre);

        for (j = 0; j < name_array[i].director_count; j++) {
            free(name_array[i].directors[j]);
        }
        free(name_array[i].directors);
    }
    
    free(budget_array);
    free(name_array);
}
