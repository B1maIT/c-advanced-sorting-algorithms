//============================================================================
// Zadanie 9_03
// 
//  Algorytmy Sortowania wew
//
//  WCY23KY3S1   Dmytro Stefko
//============================================================================

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Funkcja (Oblicz kolejna przerwe)
int getNextGap(int gap) {
    gap = (gap * 10) / 13; // Zmniejszenie przerwy
    if (gap < 1) {
        return 1;
    }
    return gap;
}

// Sortowanie metoda grzebieniowa
void combSort(int* arr, int n) {
    int gap = n;
    int swapped = 1;
    while (gap != 1 || swapped == 1) {
        gap = getNextGap(gap);
        swapped = 0;

        //Porownanie elementow z uwzglednieniem przerwy 
        for (int i = 0; i < n - gap; i++) {
            if (arr[i] > arr[i + gap]) {
                // Zamiana elementow
                int temp = arr[i];
                arr[i] = arr[i + gap];
                arr[i + gap] = temp;
                swapped = 1;
            }
        }
    }
}

// Wyswietlenie liczb w wierszach po 10
void wypisz(int* arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%6d", arr[i]);
        if ((i + 1) % 10 == 0) printf("\n");
    }
    if (n % 10 != 0) printf("\n");
}

// Funkcja (Odczyt danych z pliku)
int* odczytaj(const char* filename, int* rozmiar) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Blad otwarcia pliku");
        return NULL;
    }
    int* data = NULL;
    int liczba, licznik = 0;
    while (fscanf(file, "%d", &liczba) == 1) {
        int* tempPtr = (int*)realloc(data, (licznik + 1) * sizeof(int));
        if (!tempPtr) {
            perror("Blad relokacji pamieci");
            free(data);
            fclose(file);
            return NULL;
        }
        data = tempPtr;
        data[licznik++] = liczba;
    }
    fclose(file);
    *rozmiar = licznik;
    return data;
}

// Funkcja (Zapis danych do pliku)
void zapisz(const char* filename, int* data, int rozmiar) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Blad otwarcia pliku");
        return;
    }
    for (int i = 0; i < rozmiar; i++) {
        fprintf(file, "%6d", data[i]);
        if ((i + 1) % 10 == 0) fprintf(file, "\n");
    }
    if (rozmiar % 10 != 0) fprintf(file, "\n");
    fclose(file);
}

// Glowna funkcja programu
int main() {
    int* data = NULL;
    int rozmiar = 0;
    printf("Wybierz opcje:\n");
    printf("1. Generacja losowych wartosci\n");
    printf("2. Odczyt z pliku (we.txt)\n");
    printf("3. Wpisanie z klawiatury\n");
    int wybor;
    printf("Twoj wybor: ");
    scanf("%d", &wybor);
    switch (wybor) {
        case 1: {
            printf("Wpisz ilosc liczb do generacji: ");
            int n;
            scanf("%d", &n);
            int min = 1;
            int max = 999;
            data = (int*)malloc(n * sizeof(int));
            if (!data) {
                perror("Blad alokacji pamieci");
                return 1;
            }
            srand(time(0));
            for (int i = 0; i < n; i++) {
                data[i] = min + rand() % (max - min + 1);
            }
            rozmiar = n;
            break;
        }
        case 2: {
            data = odczytaj("we.txt", &rozmiar);
            if (!data) {
                return 1;
            }
            break;
        }
        case 3: {
            printf("Wpisz liczby do sortowania (aby skonczyc wpisz nie-liczbe):\n");
            int liczba;
            while (scanf("%d", &liczba) == 1) {
                int* tempPtr = (int*)realloc(data, (rozmiar + 1) * sizeof(int));
                if (!tempPtr) {
                    perror("Error reallocating memory");
                    free(data);
                    return 1;
                }
                data = tempPtr;
                data[rozmiar++] = liczba;
            }
            // Oczyszczenie bufora wejsciowego
            while (getchar() != '\n');
            break;
        }
        default: {
            fprintf(stderr, "Zly wybor.\n");
            return 1;
        }
    }

    // Wyswietlenie danych przed sortowaniem
    printf("Dane do sortowania:\n");
    wypisz(data, rozmiar);
    
    // Sortowanie
    combSort(data, rozmiar);
    
    // Wyswietlenie danych po sortowaniu
    printf("Dane po sortowaniu:\n");
    wypisz(data, rozmiar);
    
    // Zapis danych do pliku
    zapisz("wy.txt", data, rozmiar);

    free(data);
    return 0;
}
