/*
 * generate_dataset.cpp
 * Generates a CSV file with 50 cities and random weighted edges (distances).
 * Run this first to produce cities.csv, then run floyd_warshall.cpp.
 *
 * Compile: g++ generate_dataset.cpp -o generate_dataset
 * Run:     ./generate_dataset
 */

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>

const int NUM_CITIES = 50;
const int INF = 99999; // No direct road

// 50 Ethiopian city names
const char* cities[NUM_CITIES] = {
    "Addis Ababa", "Dire Dawa",  "Mekelle",    "Gondar",     "Hawassa",
    "Bahir Dar",   "Dessie",     "Jimma",      "Jijiga",     "Shashamane",
    "Bishoftu",    "Sodo",       "Arba Minch", "Hosaena",    "Wolkite",
    "Dilla",       "Yirgalem",   "Asella",     "Adama",      "Ambo",
    "Nekemte",     "Gimbi",      "Dembi Dolo", "Gambela",    "Metu",
    "Gore",        "Tepi",       "Mizan Teferi","Bonga",     "Woliso",
    "Butajira",    "Ziway",      "Shashemene", "Goba",       "Robe",
    "Negele",      "Moyale",     "Yabelo",     "Konso",      "Jinka",
    "Axum",        "Adwa",       "Shire",      "Humera",     "Lalibela",
    "Woldia",      "Kombolcha",  "Debre Birhan","Debre Markos","Finote Selam"
};

int main() {
    srand(42); // Fixed seed for reproducibility

    std::ofstream file("cities.csv");
    if (!file.is_open()) {
        std::cerr << "Error: Could not create cities.csv\n";
        return 1;
    }

    // Header
    file << "from,to,distance_km\n";

    int edgeCount = 0;

    // Generate edges: each city connects to ~6-10 neighbors
    for (int i = 0; i < NUM_CITIES; i++) {
        // Always connect to next city (forms a base ring so graph is connected)
        int next = (i + 1) % NUM_CITIES;
        int dist = 50 + rand() % 451; // 50 to 500 km
        file << cities[i] << "," << cities[next] << "," << dist << "\n";
        edgeCount++;

        // Add 5 random extra edges per city
        for (int k = 0; k < 5; k++) {
            int j = rand() % NUM_CITIES;
            if (j != i && j != next) {
                dist = 50 + rand() % 951; // 50 to 1000 km
                file << cities[i] << "," << cities[j] << "," << dist << "\n";
                edgeCount++;
            }
        }
    }

    file.close();

    std::cout << "Dataset generated: cities.csv\n";
    std::cout << "Cities: " << NUM_CITIES << "\n";
    std::cout << "Edges written: " << edgeCount << "\n";

    return 0;
}
