//============================================================================
// Zadanie 9_01
// 
//  Algorytmy Sortowania wew
//
//  WCY23KY3S1   Dmytro Stefko
//============================================================================

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Funkcja (do utrzymania wlasciwosci kopca)
void kopiec(int* arr, int n, int i) {
    int najwiekszy = i;     // Indeks korzenia
    int lewy = 2 * i + 1;   // Indeks lewego dziecka
    int prawy = 2 * i + 2;  // Indeks prawego dziecka

    if (lewy < n && arr[lewy] > arr[najwiekszy]) {
        najwiekszy = lewy;
    }

    if (prawy < n && arr[prawy] > arr[najwiekszy]) {
        najwiekszy = prawy;
    }

    if (najwiekszy != i) {
        int temp = arr[i];
        arr[i] = arr[najwiekszy];
        arr[najwiekszy] = temp;

        kopiec(arr, n, najwiekszy);
    }
}

// Funkcja sortowania kopcowego (heap sort)
void heapSort(int* arr, int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        kopiec(arr, n, i);
    }

    for (int i = n - 1; i >= 0; i--) {
    	
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;

        kopiec(arr, i, 0);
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
        data = (int*)realloc(data, (licznik + 1) * sizeof(int));
        if (!data) {
            perror("Blad relokacji pamieci");
            fclose(file);
            return NULL;
        }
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
    printf("Twoj wybor: ");
    int wybor;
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
                data = (int*)realloc(data, (rozmiar + 1) * sizeof(int));
                if (!data) {
                    perror("Error reallocating memory");
                    return 1;
                }
                data[rozmiar++] = liczba;
            }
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
    heapSort(data, rozmiar);
    
    // Wyswietlenie danych po sortowaniu
    printf("Dane po sortowaniu:\n");
    wypisz(data, rozmiar);
    
    // Zapis danych do pliku
    zapisz("wy.txt", data, rozmiar);

    free(data);
    return 0;
}
