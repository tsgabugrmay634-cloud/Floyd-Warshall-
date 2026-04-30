/*
 * floyd_warshall.cpp
 * All-Pairs Shortest Path using Floyd-Warshall Algorithm
 *
 * Compile (Visual Studio):
 * Build -> Build Solution
 *
 * Run:
 * Ctrl + F5
 *
 * Time Complexity:  O(V^3)
 * Space Complexity: O(V^2)
 */
#include <algorithm>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <climits>
#include <map>
#include <chrono>
#include <algorithm>   // FIXED: required for reverse()

using namespace std;

const int INF = 99999;
const int NUM_CITIES = 50;

// 50 Ethiopian cities
const string cities[NUM_CITIES] = {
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

map<string, int> cityIndex;

int dist[NUM_CITIES][NUM_CITIES];
int pred[NUM_CITIES][NUM_CITIES];

bool loadGraph(const string& filename)
{
    for (int i = 0; i < NUM_CITIES; i++)
    {
        cityIndex[cities[i]] = i;

        for (int j = 0; j < NUM_CITIES; j++)
        {
            if (i == j)
                dist[i][j] = 0;
            else
                dist[i][j] = INF;

            pred[i][j] = -1;
        }
    }

    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error: Cannot open " << filename << endl;
        return false;
    }

    string line;
    getline(file, line);

    int edgesLoaded = 0;

    while (getline(file, line))
    {
        stringstream ss(line);

        string from, to, weightStr;

        getline(ss, from, ',');
        getline(ss, to, ',');
        getline(ss, weightStr, ',');

        if (cityIndex.find(from) == cityIndex.end())
            continue;

        if (cityIndex.find(to) == cityIndex.end())
            continue;

        int u = cityIndex[from];
        int v = cityIndex[to];
        int w = stoi(weightStr);

        if (w < dist[u][v])
        {
            dist[u][v] = w;
            dist[v][u] = w;

            pred[u][v] = u;
            pred[v][u] = v;
        }

        edgesLoaded++;
    }

    file.close();

    cout << "Loaded "
         << edgesLoaded
         << " edges from "
         << filename
         << endl;

    return true;
}

void floydWarshall()
{
    for (int k = 0; k < NUM_CITIES; k++)
    {
        for (int i = 0; i < NUM_CITIES; i++)
        {
            for (int j = 0; j < NUM_CITIES; j++)
            {
                if (dist[i][k] != INF &&
                    dist[k][j] != INF)
                {
                    int newDist =
                        dist[i][k] +
                        dist[k][j];

                    if (newDist < dist[i][j])
                    {
                        dist[i][j] = newDist;

                        pred[i][j] =
                            pred[k][j];
                    }
                }
            }
        }
    }
}

vector<int> reconstructPath(int src, int dst)
{
    vector<int> path;

    if (dist[src][dst] == INF)
        return path;

    int current = dst;

    while (current != src)
    {
        path.push_back(current);

        current = pred[src][current];

        if (current == -1)
            return vector<int>();
    }

    path.push_back(src);

    reverse(
        path.begin(),
        path.end()
    );

    return path;
}

void printQuery(
    ostream& out,
    const string& from,
    const string& to)
{
    int u = cityIndex[from];
    int v = cityIndex[to];

    out << endl;
    out << "[Query] "
        << from
        << " --> "
        << to
        << endl;

    if (dist[u][v] == INF)
    {
        out << "No path found."
            << endl;
        return;
    }

    out << "Shortest Distance : "
        << dist[u][v]
        << " km"
        << endl;

    out << "Estimated Fare : ETB "
        << fixed
        << setprecision(0)
        << dist[u][v] * 15.0
        << endl;

    out << "Estimated ETA : "
        << setprecision(1)
        << dist[u][v] / 80.0
        << " hours"
        << endl;

    vector<int> path =
        reconstructPath(u, v);

    out << "Route: ";

    for (int i = 0;
         i < path.size();
         i++)
    {
        if (i > 0)
            out << " -> ";

        out << cities[path[i]];
    }

    out << endl;
}

int main()
{
    cout << "===================================="
         << endl;

    cout << "Floyd-Warshall Algorithm"
         << endl;

    cout << "Cities: "
         << NUM_CITIES
         << endl;

    cout << "===================================="
         << endl;

    if (!loadGraph("cities.csv"))
        return 1;

    cout << endl;
    cout << "Running algorithm..."
         << endl;

    auto start =
        chrono::high_resolution_clock::now();

    floydWarshall();

    auto end =
        chrono::high_resolution_clock::now();

    double time =
        chrono::duration<double, milli>(
            end - start
        ).count();

    cout << "Completed in "
         << fixed
         << setprecision(3)
         << time
         << " ms"
         << endl;

    ofstream outFile(
        "output_results.txt"
    );

    cout << endl;
    cout << "=== Sample Queries ==="
         << endl;

    vector<
        pair<string, string>
    > queries =
    {
        {"Addis Ababa","Mekelle"},
        {"Addis Ababa","Gondar"},
        {"Dire Dawa","Jimma"},
        {"Hawassa","Bahir Dar"},
        {"Axum","Gambela"},
        {"Moyale","Addis Ababa"},
        {"Lalibela","Hawassa"}
    };

    for (auto q : queries)
    {
        printQuery(
            cout,
            q.first,
            q.second
        );

        if (outFile.is_open())
        {
            printQuery(
                outFile,
                q.first,
                q.second
            );
        }
    }

    if (outFile.is_open())
    {
        outFile.close();

        cout << endl;
        cout << "Results saved to "
             << "output_results.txt"
             << endl;
    }

    cout << endl;
    cout << "Done."
         << endl;

    return 0;
}