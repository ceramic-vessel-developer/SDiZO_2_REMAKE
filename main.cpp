#include <iostream>
#include <windows.h>
#include <fstream>
#include "incidence_matrix.h"
#include "adjacency_list.h"
#include "edge_list.h"
#include "metrics.h"
#include "Menu_helper.h"


void test();
void research();
void MST();
void path();
void prim();
void kruskal();
void dijkstra();
void bellman();

long double elapsed_microseconds(LARGE_INTEGER start_time, LARGE_INTEGER end_time, LARGE_INTEGER frequency) {
    LARGE_INTEGER elapsed_time;
    elapsed_time.QuadPart = end_time.QuadPart - start_time.QuadPart;
    return static_cast<long double>(elapsed_time.QuadPart) * 1000000 / frequency.QuadPart;
}

int main() {
    int choice;
    bool error = true;
    while (error) {
        std::cout << "Wybierz funkcjonalnosc programu:\n1)Badania\n2)Testowanie funkcjonalnosci" << std::endl;

        std::cin >> choice;
        std::cout << std::endl;

        switch (choice) {
            case 1:
                research();
                error = false;
                break;
            case 2:
                test();
                error = false;
                break;
            default:
                std::cout << "Bledna wartosc" << std::endl;
                break;

        }
    }
    return 0;
}

void test(){
    int choice;
    while (true) {
        std::cout << "Wybierz problem:\n1)MST\n2)Najkrotsza droga\n3)Wyjscie" << std::endl;

        std::cin >> choice;
        std::cout << std::endl;

        switch (choice) {
            case 1:
                MST();
                break;
            case 2:
                path();
                break;
            case 3:
                return;
            default:
                std::cout << "Bledna wartosc" << std::endl;
                break;

        }
    }
}

void MST(){
    int choice;
    std::string input;
    int input_n1,input_n2;
    menu_helper* menu = nullptr;
    while (true) {
        std::cout << "1)Wprowadz plik z grafem\n2)Wygeneruj graf losowo\n3)Algortym Primma\n4)Algorytm Kruskala\n 5)Wyswietl graf\n6)Wyjscie" << std::endl;

        std::cin >> choice;
        std::cout << std::endl;

        switch (choice) {
            case 1:
                if (!menu){
                    menu = new menu_helper();
                }
                std::cout << "Wprowadz nazwe pliku" << std::endl;
                std::cin >> input;
                menu->generate_from_file(input, false);
                break;
            case 2:
                if (!menu){
                    menu = new menu_helper();
                }
                std::cout << "Wprowadz liczbe wierzcholkow" << std::endl;
                std::cin >> input_n1;
                std::cout << "Wprowadz gestosc (liczba procentow)" << std::endl;
                std::cin >> input_n2;
                menu->generate_random(input_n1,input_n2, false);
                break;
            case 3:
                if (!menu){
                    std::cout << "Nie wprowadzono grafu!" << std::endl;
                    break;
                }
                menu->primm();
                break;
            case 4:
                if (!menu){
                    std::cout << "Nie wprowadzono grafu!" << std::endl;
                    break;
                }
                menu->kruskal();
                break;
            case 5:
                if (!menu){
                    std::cout << "Nie wprowadzono grafu!" << std::endl;
                    break;
                }
                menu->display_both();
                break;
            case 6:
                delete menu;
                return;
            default:
                std::cout << "Bledna wartosc" << std::endl;
                break;

        }
    }

}

void path(){
    int choice;

    std::string input;
    int input_n1,input_n2;
    menu_helper* menu = nullptr;
    while (true) {
        std::cout << "1)Wprowadz plik z grafem\n2)Wygeneruj graf losowo\n3)Algortym Dijkstry\n4)Algorytm Bellmana-Forda\n 5)Wyswietl graf\n6)Wyjscie" << std::endl;

        std::cin >> choice;
        std::cout << std::endl;

        switch (choice) {
            case 1:
                if (!menu){
                    menu = new menu_helper();
                }
                std::cout << "Wprowadz nazwe pliku" << std::endl;
                std::cin >> input;
                menu->generate_from_file(input, true);
                break;
            case 2:
                if (!menu){
                    menu = new menu_helper();
                }
                std::cout << "Wprowadz liczbe wierzcholkow" << std::endl;
                std::cin >> input_n1;
                std::cout << "Wprowadz gestosc (liczba procentow)" << std::endl;
                std::cin >> input_n2;
                menu->generate_random(input_n1,input_n2, true);
                break;
            case 3:
                if (!menu){
                    std::cout << "Nie wprowadzono grafu!" << std::endl;
                    break;
                }
                std::cout << "Wprowadz wierzhcolek poczatkowy" << std::endl;
                std::cin >> input_n1;
                std::cout << "Wprowadz wierzcholek koncowy" << std::endl;
                std::cin >> input_n2;
                menu->dijkstra(input_n1,input_n2);
                break;
            case 4:
                if (!menu){
                    std::cout << "Nie wprowadzono grafu!" << std::endl;
                    break;
                }
                std::cout << "Wprowadz wierzhcolek poczatkowy" << std::endl;
                std::cin >> input_n1;
                std::cout << "Wprowadz wierzcholek koncowy" << std::endl;
                std::cin >> input_n2;
                menu->bellman_ford(input_n1,input_n2);
                break;

            case 5:
                if (!menu){
                    std::cout << "Nie wprowadzono grafu!" << std::endl;
                    break;
                }
                menu->display_both();
                break;
            case 6:
                delete menu;
                return;
            default:
                std::cout << "Bledna wartosc" << std::endl;
                break;

        }
    }


}

void research(){
    prim();
    kruskal();
    dijkstra();
    bellman();
}

void prim(){
    const int number_of_tests = 100;
    int sizes []= {20,40,60,80,100};
    int densities[] = {25,50,75,99};
    int size,density;
    long double times[3] = {0, 0, 0};
    long double operations[3] = {0, 0, 0};
    size_t memory[3] = {0, 0, 0};
    LARGE_INTEGER start_time, end_time, frequency;
    OperationMetrics metrics;
    std::fstream f;
    std::string path = "../txt_files/prim.txt";
    adjacency_list* list;
    incidence_matrix* matrix;
    edge_list* edges;

    QueryPerformanceFrequency(&frequency);
    f.open(path,std::ios::out);
    f << "size density time_list time_matrix time_edge mem_list mem_matrix mem_edge ops_list ops_matrix ops_edge" << std::endl;
    f.close();

    for (int i = 0; i < 5; ++i) {
        size = sizes[i];
        for (int j = 0; j < 4; ++j) {
            density = densities[j];
            times[0] = times[1] = times[2] = 0;
            operations[0] = operations[1] = operations[2] = 0;

            list = new adjacency_list(size,density,false);
            list->generate_graph(size);
            memory[0] = list->memory_bytes();
            delete list;

            matrix = new incidence_matrix(size,density,false);
            matrix->generate_matrix(size);
            memory[1] = matrix->memory_bytes();
            delete matrix;

            edges = new edge_list(size,density,false);
            edges->generate_graph(size);
            memory[2] = edges->memory_bytes();
            delete edges;

            for (int k = 0; k < number_of_tests; ++k) {
                std::cout<< "PRIM LIST " << i << ' '<< j <<' '<< k << std::endl;
                list = new adjacency_list(size,density,false);
                list->generate_graph(size);
                metrics.reset();
                QueryPerformanceCounter(&start_time);
                list->prim(nullptr, false, &metrics);
                QueryPerformanceCounter(&end_time);
                times[0] += elapsed_microseconds(start_time, end_time, frequency);
                operations[0] += metrics.total_operations();
                delete list;
            }
            times[0] /= number_of_tests;
            operations[0] /= number_of_tests;

            for (int k = 0; k < number_of_tests; ++k) {
                std::cout<< "PRIM MATRIX " << i << ' '<< j <<' '<< k << std::endl;
                matrix = new incidence_matrix(size,density,false);
                matrix->generate_matrix(size);
                metrics.reset();
                QueryPerformanceCounter(&start_time);
                matrix->prim(nullptr, nullptr, false, &metrics);
                QueryPerformanceCounter(&end_time);
                times[1] += elapsed_microseconds(start_time, end_time, frequency);
                operations[1] += metrics.total_operations();
                delete matrix;
            }
            times[1] /= number_of_tests;
            operations[1] /= number_of_tests;

            for (int k = 0; k < number_of_tests; ++k) {
                std::cout<< "PRIM EDGE " << i << ' '<< j <<' '<< k << std::endl;
                edges = new edge_list(size,density,false);
                edges->generate_graph(size);
                metrics.reset();
                QueryPerformanceCounter(&start_time);
                edges->prim(nullptr, false, &metrics);
                QueryPerformanceCounter(&end_time);
                times[2] += elapsed_microseconds(start_time, end_time, frequency);
                operations[2] += metrics.total_operations();
                delete edges;
            }
            times[2] /= number_of_tests;
            operations[2] /= number_of_tests;

            f.open(path,std::ios::app);
            f << size << ' ' << density
              << ' ' << times[0] << ' ' << times[1] << ' ' << times[2]
              << ' ' << memory[0] << ' ' << memory[1] << ' ' << memory[2]
              << ' ' << operations[0] << ' ' << operations[1] << ' ' << operations[2]
              << std::endl;
            f.close();
        }
    }
}

void kruskal(){
    const int number_of_tests = 100;
    int sizes []= {20,40,60,80,100};
    int densities[] = {25,50,75,99};
    int size,density;
    long double times[3] = {0, 0, 0};
    long double operations[3] = {0, 0, 0};
    size_t memory[3] = {0, 0, 0};
    LARGE_INTEGER start_time, end_time, frequency;
    OperationMetrics metrics;
    std::fstream f;
    std::string path = "../txt_files/kruskal.txt";
    adjacency_list* list;
    incidence_matrix* matrix;
    edge_list* edges;

    QueryPerformanceFrequency(&frequency);
    f.open(path,std::ios::out);
    f << "size density time_list time_matrix time_edge mem_list mem_matrix mem_edge ops_list ops_matrix ops_edge" << std::endl;
    f.close();

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 4; ++j) {
            size = sizes[i];
            density = densities[j];
            times[0] = times[1] = times[2] = 0;
            operations[0] = operations[1] = operations[2] = 0;

            list = new adjacency_list(size,density,false);
            list->generate_graph(size);
            memory[0] = list->memory_bytes();
            delete list;

            matrix = new incidence_matrix(size,density,false);
            matrix->generate_matrix(size);
            memory[1] = matrix->memory_bytes();
            delete matrix;

            edges = new edge_list(size,density,false);
            edges->generate_graph(size);
            memory[2] = edges->memory_bytes();
            delete edges;

            for (int k = 0; k < number_of_tests; ++k) {
                std::cout<< "KRUSKAL LIST " << i << ' '<< j <<' '<< k << std::endl;
                list = new adjacency_list(size,density,false);
                list->generate_graph(size);
                metrics.reset();
                QueryPerformanceCounter(&start_time);
                list->kruskal(nullptr, false, &metrics);
                QueryPerformanceCounter(&end_time);
                times[0] += elapsed_microseconds(start_time, end_time, frequency);
                operations[0] += metrics.total_operations();
                delete list;
            }
            times[0] /= number_of_tests;
            operations[0] /= number_of_tests;

            for (int k = 0; k < number_of_tests; ++k) {
                matrix = new incidence_matrix(size,density,false);
                std::cout<< "KRUSKAL MATRIX " << i << ' '<< j <<' '<< k << std::endl;
                matrix->generate_matrix(size);
                metrics.reset();
                QueryPerformanceCounter(&start_time);
                matrix->kruskal(nullptr, false, &metrics);
                QueryPerformanceCounter(&end_time);
                times[1] += elapsed_microseconds(start_time, end_time, frequency);
                operations[1] += metrics.total_operations();
                delete matrix;
            }
            times[1] /= number_of_tests;
            operations[1] /= number_of_tests;

            for (int k = 0; k < number_of_tests; ++k) {
                std::cout<< "KRUSKAL EDGE " << i << ' '<< j <<' '<< k << std::endl;
                edges = new edge_list(size,density,false);
                edges->generate_graph(size);
                metrics.reset();
                QueryPerformanceCounter(&start_time);
                edges->kruskal(nullptr, false, &metrics);
                QueryPerformanceCounter(&end_time);
                times[2] += elapsed_microseconds(start_time, end_time, frequency);
                operations[2] += metrics.total_operations();
                delete edges;
            }
            times[2] /= number_of_tests;
            operations[2] /= number_of_tests;

            f.open(path,std::ios::app);
            f << size << ' ' << density
              << ' ' << times[0] << ' ' << times[1] << ' ' << times[2]
              << ' ' << memory[0] << ' ' << memory[1] << ' ' << memory[2]
              << ' ' << operations[0] << ' ' << operations[1] << ' ' << operations[2]
              << std::endl;
            f.close();
        }
    }

}

void dijkstra(){
    const int number_of_tests = 100;
    int sizes []= {20,40,60,80,100};
    int densities[] = {25,50,75,99};
    int size,density, start, end;
    long double times[3] = {0, 0, 0};
    long double operations[3] = {0, 0, 0};
    size_t memory[3] = {0, 0, 0};
    LARGE_INTEGER start_time, end_time, frequency;
    OperationMetrics metrics;
    std::fstream f;
    std::string path = "../txt_files/dijkstra.txt";
    adjacency_list* list;
    incidence_matrix* matrix;
    edge_list* edges;

    QueryPerformanceFrequency(&frequency);
    f.open(path,std::ios::out);
    f << "size density time_list time_matrix time_edge mem_list mem_matrix mem_edge ops_list ops_matrix ops_edge" << std::endl;
    f.close();

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 4; ++j) {
            size = sizes[i];
            density = densities[j];
            times[0] = times[1] = times[2] = 0;
            operations[0] = operations[1] = operations[2] = 0;

            list = new adjacency_list(size,density,true);
            list->generate_graph(size);
            memory[0] = list->memory_bytes();
            delete list;

            matrix = new incidence_matrix(size,density,true);
            matrix->generate_matrix(size);
            memory[1] = matrix->memory_bytes();
            delete matrix;

            edges = new edge_list(size,density,true);
            edges->generate_graph(size);
            memory[2] = edges->memory_bytes();
            delete edges;

            for (int k = 0; k < number_of_tests; ++k) {
                list = new adjacency_list(size,density,true);
                std::cout<< "Disjkstra LIST " << i << ' '<< j <<' '<< k << std::endl;
                list->generate_graph(size);
                start = rand()%size;
                end = rand()%size;
                metrics.reset();
                QueryPerformanceCounter(&start_time);
                list->dijkstra(start,end, nullptr, nullptr, false, &metrics);
                QueryPerformanceCounter(&end_time);
                times[0] += elapsed_microseconds(start_time, end_time, frequency);
                operations[0] += metrics.total_operations();
                delete list;
            }
            times[0] /= number_of_tests;
            operations[0] /= number_of_tests;

            for (int k = 0; k < number_of_tests; ++k) {
                matrix = new incidence_matrix(size,density,true);
                matrix->generate_matrix(size);
                std::cout<< "Disjkstra MATRIX " << i << ' '<< j <<' '<< k << std::endl;
                start = rand()%size;
                end = rand()%size;
                metrics.reset();
                QueryPerformanceCounter(&start_time);
                matrix->dijkstra(start,end, nullptr, nullptr, false, &metrics);
                QueryPerformanceCounter(&end_time);
                times[1] += elapsed_microseconds(start_time, end_time, frequency);
                operations[1] += metrics.total_operations();
                delete matrix;
            }
            times[1] /= number_of_tests;
            operations[1] /= number_of_tests;

            for (int k = 0; k < number_of_tests; ++k) {
                edges = new edge_list(size,density,true);
                edges->generate_graph(size);
                std::cout<< "Disjkstra EDGE " << i << ' '<< j <<' '<< k << std::endl;
                start = rand()%size;
                end = rand()%size;
                metrics.reset();
                QueryPerformanceCounter(&start_time);
                edges->dijkstra(start,end, nullptr, nullptr, false, &metrics);
                QueryPerformanceCounter(&end_time);
                times[2] += elapsed_microseconds(start_time, end_time, frequency);
                operations[2] += metrics.total_operations();
                delete edges;
            }
            times[2] /= number_of_tests;
            operations[2] /= number_of_tests;

            f.open(path,std::ios::app);
            f << size << ' ' << density
              << ' ' << times[0] << ' ' << times[1] << ' ' << times[2]
              << ' ' << memory[0] << ' ' << memory[1] << ' ' << memory[2]
              << ' ' << operations[0] << ' ' << operations[1] << ' ' << operations[2]
              << std::endl;
            f.close();
        }
    }


}

void bellman(){
    const int number_of_tests = 100;
    int sizes []= {20,40,60,80,100};
    int densities[] = {25,50,75,99};
    int size,density, start, end;
    long double times[3] = {0, 0, 0};
    long double operations[3] = {0, 0, 0};
    size_t memory[3] = {0, 0, 0};
    LARGE_INTEGER start_time, end_time, frequency;
    OperationMetrics metrics;
    std::fstream f;
    std::string path = "../txt_files/bellman.txt";
    adjacency_list* list;
    incidence_matrix* matrix;
    edge_list* edges;

    QueryPerformanceFrequency(&frequency);
    f.open(path,std::ios::out);
    f << "size density time_list time_matrix time_edge mem_list mem_matrix mem_edge ops_list ops_matrix ops_edge" << std::endl;
    f.close();

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 4; ++j) {
            size = sizes[i];
            density = densities[j];
            times[0] = times[1] = times[2] = 0;
            operations[0] = operations[1] = operations[2] = 0;

            list = new adjacency_list(size,density,true);
            list->generate_graph(size);
            memory[0] = list->memory_bytes();
            delete list;

            matrix = new incidence_matrix(size,density,true);
            matrix->generate_matrix(size);
            memory[1] = matrix->memory_bytes();
            delete matrix;

            edges = new edge_list(size,density,true);
            edges->generate_graph(size);
            memory[2] = edges->memory_bytes();
            delete edges;

            for (int k = 0; k < number_of_tests; ++k) {
                list = new adjacency_list(size,density,true);
                std::cout<< "Bellman LIST " << i << ' '<< j <<' '<< k << std::endl;
                list->generate_graph(size);
                start = rand()%size;
                end = rand()%size;
                metrics.reset();
                QueryPerformanceCounter(&start_time);
                list->bellman_ford(start,end, nullptr, nullptr, false, &metrics);
                QueryPerformanceCounter(&end_time);
                times[0] += elapsed_microseconds(start_time, end_time, frequency);
                operations[0] += metrics.total_operations();
                delete list;
            }
            times[0] /= number_of_tests;
            operations[0] /= number_of_tests;

            for (int k = 0; k < number_of_tests; ++k) {
                matrix = new incidence_matrix(size,density, true);
                matrix->generate_matrix(size);
                std::cout<< "Bellman MATRIX " << i << ' '<< j <<' '<< k << std::endl;
                start = rand()%size;
                end = rand()%size;
                metrics.reset();
                QueryPerformanceCounter(&start_time);
                matrix->bellman_ford(start,end, nullptr, nullptr, false, &metrics);
                QueryPerformanceCounter(&end_time);
                times[1] += elapsed_microseconds(start_time, end_time, frequency);
                operations[1] += metrics.total_operations();
                delete matrix;
            }
            times[1] /= number_of_tests;
            operations[1] /= number_of_tests;

            for (int k = 0; k < number_of_tests; ++k) {
                edges = new edge_list(size,density,true);
                edges->generate_graph(size);
                std::cout<< "Bellman EDGE " << i << ' '<< j <<' '<< k << std::endl;
                start = rand()%size;
                end = rand()%size;
                metrics.reset();
                QueryPerformanceCounter(&start_time);
                edges->bellman_ford(start,end, nullptr, nullptr, false, &metrics);
                QueryPerformanceCounter(&end_time);
                times[2] += elapsed_microseconds(start_time, end_time, frequency);
                operations[2] += metrics.total_operations();
                delete edges;
            }
            times[2] /= number_of_tests;
            operations[2] /= number_of_tests;

            f.open(path,std::ios::app);
            f << size << ' ' << density
              << ' ' << times[0] << ' ' << times[1] << ' ' << times[2]
              << ' ' << memory[0] << ' ' << memory[1] << ' ' << memory[2]
              << ' ' << operations[0] << ' ' << operations[1] << ' ' << operations[2]
              << std::endl;
            f.close();
        }
    }



}


