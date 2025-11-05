/*
Willkommen zum achten Aufgabenblatt vom Programmierkurs. Auf diesem Aufabenblatt geht es um Pointer und Arrays.

Um die Tests für dieses Blatt zu kompilieren und zu starten, führen Sie den folgenden Befehl aus:
clang -std=c11 -g -Wall 08ex_test.c -o 08ex_test.o -lm && ./08ex_test.o
*/

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "turtlecanvas.h"

/*
Aufgabe 1a:
Lesen Sie das Headerfile `turtlecanvas.h`. Diese Funktion soll die Turtle `d` Schritte vorwärts machen lassen.
*/
void turtle_advance_by(TurtleCanvas *c, uint32_t d) {
    if (c == NULL) {
        return;
    }

    for (uint32_t step = 0; step < d; ++step) {
        turtle_advance(c);
    }
}

/*
Aufgabe 1b:
Füllen Sie die Turtlecanvas mit horizontalen, abwechselnd schwarzen und weißen Linien (die unterste Zeile soll
schwarz gefärbt werden). Die Turtle ist anfangs an Position (0, 0), ist nach rechts orientiert, und zeichnet schwarz.
*/
void turtle_stripes(TurtleCanvas *c) {
    if (c == NULL) {
        return;
    }

    size_t width = turtle_canvas_width(c);
    size_t height = turtle_canvas_height(c);

    if (width == 0 || height == 0) {
        return;
    }

    for (size_t row = 0; row < height; ++row) {
        bool paint_black = (row % 2) == 0;

        if (c->draw_black != paint_black) {
            turtle_toggle_color(c);
        }

        while (c->orientation != East) {
            turtle_rotate_right(c);
        }

        for (size_t column = 0; column < width; ++column) {
            turtle_advance(c);
        }

        if (row + 1 < height) {
            turtle_rotate_left(c);
            turtle_advance(c);
            turtle_rotate_right(c);
        }
    }
}

/*
Aufgabe 1c:
Lesen Sie die Implementierungen der Turtlecanvas-Funktionen weiter unten in der "turtlecanvas.h".
Der Quellcode sollte vollständig verständlich und unüberraschend sein.
Hinweis: Diese Aufgabe wird nicht bewertet.
*/

/*
Aufgabe 2a:
Geben Sie einen Pointer auf das erste Vorkommen der größten Zahl im Eingabearray zurück.
*/
uint16_t *find_maximal_number(uint16_t numbers[], size_t numbers_len) {
    if (numbers == NULL || numbers_len == 0) {
        return NULL;
    }

    size_t max_index = 0;

    for (size_t i = 1; i < numbers_len; ++i) {
        if (numbers[i] > numbers[max_index]) {
            max_index = i;
        }
    }

    return numbers + max_index;
}

/*
Aufgabe 2b:
Geben Sie (einen Pointer auf) das Teilarray zurück, welches ab dem ersten Vorkommen der größten Zahl im Eingabearray beginnt.
*/
uint16_t *find_subarray_starting_at_maximal_number(uint16_t numbers[], size_t numbers_len) {
    return find_maximal_number(numbers, numbers_len);
}

/*
Aufgabe 2c:
Geben Sie die größtmögliche Distanz zwischen zwei Zahlenwerten aus dem Array `numbers` zurück.
Beispiel: Im Array {1, 3, 7, 4} ist die größte Distanz die zwischen 1 und 7, und beträgt damit `6`.
*/
uint16_t find_maximum_distance(uint16_t numbers[], size_t numbers_len) {
    if (numbers == NULL || numbers_len == 0) {
        return 0;
    }

    uint16_t min_value = numbers[0];
    uint16_t max_value = numbers[0];

    for (size_t i = 1; i < numbers_len; ++i) {
        if (numbers[i] < min_value) {
            min_value = numbers[i];
        }
        if (numbers[i] > max_value) {
            max_value = numbers[i];
        }
    }

    return max_value - min_value;
}

/*
Aufgabe 2d:
Geben Sie die kleinstmögliche Distanz zwischen zwei Zahlenwerten aus dem Array `numbers` zurück.
Beispiel: Im Array {1, 3, 7, 4} ist die kleinste Distanz die zwischen 3 und 4, und beträgt damit `1`.
*/
uint16_t find_minimum_distance(uint16_t numbers[], size_t numbers_len) {
    if (numbers == NULL || numbers_len < 2) {
        return 0;
    }

    uint16_t min_distance = UINT16_MAX;

    for (size_t i = 0; i < numbers_len; ++i) {
        for (size_t j = i + 1; j < numbers_len; ++j) {
            uint16_t value_a = numbers[i];
            uint16_t value_b = numbers[j];

            if (value_a > value_b) {
                uint16_t difference = value_a - value_b;
                if (difference < min_distance) {
                    min_distance = difference;
                }
            } else {
                uint16_t difference = value_b - value_a;
                if (difference < min_distance) {
                    min_distance = difference;
                }
            }

            if (min_distance == 0) {
                return 0;
            }
        }
    }

    return min_distance;
}

/*
Aufgabe 2e:
Schreiben Sie die ersten `numbers_len` Quadratzahlen aufsteigend in das gegebene Array `numbers`.
Hinweis: Wir starten bei `1`. Sollte numbers_len also `5` sein, sind die ersten 5 Quadratzahlen bis
einschließlich die von 5 gemeint: 1, 4, 9, 16, 25.
*/
void square_ascending(uint16_t numbers[], size_t numbers_len) {
    if (numbers == NULL) {
        return;
    }

    for (size_t i = 0; i < numbers_len; ++i) {
        uint16_t value = (uint16_t)(i + 1);
        numbers[i] = value * value;
    }
}

/*
Aufgabe 2f:
Füllen Sie das Array `out` mit den aufsteigend sortierten Zahlen aus dem `in` Array. Beide Arrays haben die Länge `len`.
Beispiel: Ist `in` {1, 4, 3, 7, 4}, so soll `out` am Ende {1, 3, 4, 4, 7} sein.
*/
void sort_ascending(uint16_t in[], uint16_t out[], size_t len) {
    if (in == NULL || out == NULL) {
        return;
    }

    for (size_t i = 0; i < len; ++i) {
        out[i] = in[i];
    }

    for (size_t i = 0; i < len; ++i) {
        size_t min_index = i;

        for (size_t j = i + 1; j < len; ++j) {
            if (out[j] < out[min_index]) {
                min_index = j;
            }
        }

        uint16_t temp = out[i];
        out[i] = out[min_index];
        out[min_index] = temp;
    }
}
