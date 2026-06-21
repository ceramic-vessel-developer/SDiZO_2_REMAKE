#include <iostream>
#include <windows.h>
#include <fstream>
#include "incidence_matrix.h"
#include "adjacency_list.h"
#include "edge_list.h"
#include "metrics.h"
#include "graph_builder.h"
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

struct BenchmarkResults {
    long double times[3] = {0, 0, 0};
    OperationMetrics metrics[3];
    size_t memory[3] = {0, 0, 0};
    size_t memory_total[3] = {0, 0, 0};
};

void write_benchmark_header(std::fstream& f) {
    f << "size density"
      << " time_list time_matrix time_edge"
      << " mem_list mem_matrix mem_edge"
      << " mem_total_list mem_total_matrix mem_total_edge"
      << " cmp_list cmp_matrix cmp_edge"
      << " edge_acc_list edge_acc_matrix edge_acc_edge"
      << " relax_list relax_matrix relax_edge"
      << " heap_list heap_matrix heap_edge"
      << " ops_list ops_matrix ops_edge"
      << std::endl;
}

void write_benchmark_row(std::fstream& f, int size, int density, const BenchmarkResults& results) {
    f << size << ' ' << density;
    for (int i = 0; i < 3; ++i) {
        f << ' ' << results.times[i];
    }
    for (int i = 0; i < 3; ++i) {
        f << ' ' << results.memory[i];
    }
    for (int i = 0; i < 3; ++i) {
        f << ' ' << results.memory_total[i];
    }
    for (int i = 0; i < 3; ++i) {
        f << ' ' << results.metrics[i].comparisons;
    }
    for (int i = 0; i < 3; ++i) {
        f << ' ' << results.metrics[i].edge_accesses;
    }
    for (int i = 0; i < 3; ++i) {
        f << ' ' << results.metrics[i].relaxations;
    }
    for (int i = 0; i < 3; ++i) {
        f << ' ' << results.metrics[i].heap_operations;
    }
    for (int i = 0; i < 3; ++i) {
        f << ' ' << results.metrics[i].total_operations();
    }
    f << std::endl;
}

void finalize_benchmark_results(BenchmarkResults& results, int number_of_tests) {
    for (int i = 0; i < 3; ++i) {
        results.times[i] /= number_of_tests;
        results.metrics[i].divide(number_of_tests);
    }
}

void sample_memory(
    BenchmarkResults& results,
    int size,
    int density,
    bool directed,
    BenchmarkAlgorithm algo,
    int number_of_tests) {
    size_t mem_sum[3] = {0, 0, 0};
    size_t mem_total_sum[3] = {0, 0, 0};

    for (int k = 0; k < number_of_tests; ++k) {
        const uint32_t seed = benchmark_seed(size, density, k);
        adjacency_list list(size, density, directed);
        incidence_matrix matrix(size, density, directed);
        edge_list edges(size, density, directed);
        populate_graphs(list, matrix, edges, size, density, directed, seed);

        mem_sum[0] += list.memory_bytes();
        mem_sum[1] += matrix.memory_bytes();
        mem_sum[2] += edges.memory_bytes();
        mem_total_sum[0] += list.total_memory_bytes(algo);
        mem_total_sum[1] += matrix.total_memory_bytes(algo);
        mem_total_sum[2] += edges.total_memory_bytes(algo);
    }

    for (int i = 0; i < 3; ++i) {
        results.memory[i] = mem_sum[i] / number_of_tests;
        results.memory_total[i] = mem_total_sum[i] / number_of_tests;
    }
}

void run_prim_benchmark() {
    const int number_of_tests = 100;
    int sizes[] = {20, 40, 60, 80, 100};
    int densities[] = {25, 50, 75, 99};
    LARGE_INTEGER start_time, end_time, frequency;
    OperationMetrics metrics;
    std::fstream f;
    const std::string path = "../txt_files/prim.txt";

    QueryPerformanceFrequency(&frequency);
    f.open(path, std::ios::out);
    write_benchmark_header(f);
    f.close();

    for (int i = 0; i < 5; ++i) {
        const int size = sizes[i];
        for (int j = 0; j < 4; ++j) {
            const int density = densities[j];
            BenchmarkResults results;
            sample_memory(results, size, density, false, BenchmarkAlgorithm::Prim, number_of_tests);

            for (int k = 0; k < number_of_tests; ++k) {
                const uint32_t seed = benchmark_seed(size, density, k);
                std::cout << "PRIM " << i << ' ' << j << ' ' << k << std::endl;

                {
                    adjacency_list* list = new adjacency_list(size, density, false);
                    incidence_matrix matrix(size, density, false);
                    edge_list edges(size, density, false);
                    populate_graphs(*list, matrix, edges, size, density, false, seed);
                    metrics.reset();
                    QueryPerformanceCounter(&start_time);
                    list->prim(nullptr, false, &metrics);
                    QueryPerformanceCounter(&end_time);
                    results.times[0] += elapsed_microseconds(start_time, end_time, frequency);
                    results.metrics[0].add(metrics);
                    delete list;
                }

                {
                    adjacency_list list(size, density, false);
                    incidence_matrix* matrix = new incidence_matrix(size, density, false);
                    edge_list edges(size, density, false);
                    populate_graphs(list, *matrix, edges, size, density, false, seed);
                    metrics.reset();
                    QueryPerformanceCounter(&start_time);
                    matrix->prim(nullptr, nullptr, false, &metrics);
                    QueryPerformanceCounter(&end_time);
                    results.times[1] += elapsed_microseconds(start_time, end_time, frequency);
                    results.metrics[1].add(metrics);
                    delete matrix;
                }

                {
                    adjacency_list list(size, density, false);
                    incidence_matrix matrix(size, density, false);
                    edge_list* edges = new edge_list(size, density, false);
                    populate_graphs(list, matrix, *edges, size, density, false, seed);
                    metrics.reset();
                    QueryPerformanceCounter(&start_time);
                    edges->prim(nullptr, false, &metrics);
                    QueryPerformanceCounter(&end_time);
                    results.times[2] += elapsed_microseconds(start_time, end_time, frequency);
                    results.metrics[2].add(metrics);
                    delete edges;
                }
            }

            finalize_benchmark_results(results, number_of_tests);
            f.open(path, std::ios::app);
            write_benchmark_row(f, size, density, results);
            f.close();
        }
    }
}

void run_kruskal_benchmark() {
    const int number_of_tests = 100;
    int sizes[] = {20, 40, 60, 80, 100};
    int densities[] = {25, 50, 75, 99};
    LARGE_INTEGER start_time, end_time, frequency;
    OperationMetrics metrics;
    std::fstream f;
    const std::string path = "../txt_files/kruskal.txt";

    QueryPerformanceFrequency(&frequency);
    f.open(path, std::ios::out);
    write_benchmark_header(f);
    f.close();

    for (int i = 0; i < 5; ++i) {
        const int size = sizes[i];
        for (int j = 0; j < 4; ++j) {
            const int density = densities[j];
            BenchmarkResults results;
            sample_memory(results, size, density, false, BenchmarkAlgorithm::Kruskal, number_of_tests);

            for (int k = 0; k < number_of_tests; ++k) {
                const uint32_t seed = benchmark_seed(size, density, k);
                std::cout << "KRUSKAL " << i << ' ' << j << ' ' << k << std::endl;

                {
                    adjacency_list* list = new adjacency_list(size, density, false);
                    incidence_matrix matrix(size, density, false);
                    edge_list edges(size, density, false);
                    populate_graphs(*list, matrix, edges, size, density, false, seed);
                    metrics.reset();
                    QueryPerformanceCounter(&start_time);
                    list->kruskal(nullptr, false, &metrics);
                    QueryPerformanceCounter(&end_time);
                    results.times[0] += elapsed_microseconds(start_time, end_time, frequency);
                    results.metrics[0].add(metrics);
                    delete list;
                }

                {
                    adjacency_list list(size, density, false);
                    incidence_matrix* matrix = new incidence_matrix(size, density, false);
                    edge_list edges(size, density, false);
                    populate_graphs(list, *matrix, edges, size, density, false, seed);
                    metrics.reset();
                    QueryPerformanceCounter(&start_time);
                    matrix->kruskal(nullptr, false, &metrics);
                    QueryPerformanceCounter(&end_time);
                    results.times[1] += elapsed_microseconds(start_time, end_time, frequency);
                    results.metrics[1].add(metrics);
                    delete matrix;
                }

                {
                    adjacency_list list(size, density, false);
                    incidence_matrix matrix(size, density, false);
                    edge_list* edges = new edge_list(size, density, false);
                    populate_graphs(list, matrix, *edges, size, density, false, seed);
                    metrics.reset();
                    QueryPerformanceCounter(&start_time);
                    edges->kruskal(nullptr, false, &metrics);
                    QueryPerformanceCounter(&end_time);
                    results.times[2] += elapsed_microseconds(start_time, end_time, frequency);
                    results.metrics[2].add(metrics);
                    delete edges;
                }
            }

            finalize_benchmark_results(results, number_of_tests);
            f.open(path, std::ios::app);
            write_benchmark_row(f, size, density, results);
            f.close();
        }
    }
}

void run_dijkstra_benchmark() {
    const int number_of_tests = 100;
    int sizes[] = {20, 40, 60, 80, 100};
    int densities[] = {25, 50, 75, 99};
    LARGE_INTEGER start_time, end_time, frequency;
    OperationMetrics metrics;
    std::fstream f;
    const std::string path = "../txt_files/dijkstra.txt";

    QueryPerformanceFrequency(&frequency);
    f.open(path, std::ios::out);
    write_benchmark_header(f);
    f.close();

    for (int i = 0; i < 5; ++i) {
        const int size = sizes[i];
        for (int j = 0; j < 4; ++j) {
            const int density = densities[j];
            BenchmarkResults results;
            sample_memory(results, size, density, true, BenchmarkAlgorithm::Dijkstra, number_of_tests);

            for (int k = 0; k < number_of_tests; ++k) {
                const uint32_t seed = benchmark_seed(size, density, k);
                const int source = benchmark_source(size, density, k);
                std::cout << "DIJKSTRA " << i << ' ' << j << ' ' << k << std::endl;

                {
                    adjacency_list* list = new adjacency_list(size, density, true);
                    incidence_matrix matrix(size, density, true);
                    edge_list edges(size, density, true);
                    populate_graphs(*list, matrix, edges, size, density, true, seed);
                    metrics.reset();
                    QueryPerformanceCounter(&start_time);
                    list->dijkstra(source, 0, nullptr, nullptr, false, &metrics);
                    QueryPerformanceCounter(&end_time);
                    results.times[0] += elapsed_microseconds(start_time, end_time, frequency);
                    results.metrics[0].add(metrics);
                    delete list;
                }

                {
                    adjacency_list list(size, density, true);
                    incidence_matrix* matrix = new incidence_matrix(size, density, true);
                    edge_list edges(size, density, true);
                    populate_graphs(list, *matrix, edges, size, density, true, seed);
                    metrics.reset();
                    QueryPerformanceCounter(&start_time);
                    matrix->dijkstra(source, 0, nullptr, nullptr, false, &metrics);
                    QueryPerformanceCounter(&end_time);
                    results.times[1] += elapsed_microseconds(start_time, end_time, frequency);
                    results.metrics[1].add(metrics);
                    delete matrix;
                }

                {
                    adjacency_list list(size, density, true);
                    incidence_matrix matrix(size, density, true);
                    edge_list* edges = new edge_list(size, density, true);
                    populate_graphs(list, matrix, *edges, size, density, true, seed);
                    metrics.reset();
                    QueryPerformanceCounter(&start_time);
                    edges->dijkstra(source, 0, nullptr, nullptr, false, &metrics);
                    QueryPerformanceCounter(&end_time);
                    results.times[2] += elapsed_microseconds(start_time, end_time, frequency);
                    results.metrics[2].add(metrics);
                    delete edges;
                }
            }

            finalize_benchmark_results(results, number_of_tests);
            f.open(path, std::ios::app);
            write_benchmark_row(f, size, density, results);
            f.close();
        }
    }
}

void run_bellman_benchmark() {
    const int number_of_tests = 100;
    int sizes[] = {20, 40, 60, 80, 100};
    int densities[] = {25, 50, 75, 99};
    LARGE_INTEGER start_time, end_time, frequency;
    OperationMetrics metrics;
    std::fstream f;
    const std::string path = "../txt_files/bellman.txt";

    QueryPerformanceFrequency(&frequency);
    f.open(path, std::ios::out);
    write_benchmark_header(f);
    f.close();

    for (int i = 0; i < 5; ++i) {
        const int size = sizes[i];
        for (int j = 0; j < 4; ++j) {
            const int density = densities[j];
            BenchmarkResults results;
            sample_memory(results, size, density, true, BenchmarkAlgorithm::BellmanFord, number_of_tests);

            for (int k = 0; k < number_of_tests; ++k) {
                const uint32_t seed = benchmark_seed(size, density, k);
                const int source = benchmark_source(size, density, k);
                std::cout << "BELLMAN " << i << ' ' << j << ' ' << k << std::endl;

                {
                    adjacency_list* list = new adjacency_list(size, density, true);
                    incidence_matrix matrix(size, density, true);
                    edge_list edges(size, density, true);
                    populate_graphs(*list, matrix, edges, size, density, true, seed);
                    metrics.reset();
                    QueryPerformanceCounter(&start_time);
                    list->bellman_ford(source, 0, nullptr, nullptr, false, &metrics);
                    QueryPerformanceCounter(&end_time);
                    results.times[0] += elapsed_microseconds(start_time, end_time, frequency);
                    results.metrics[0].add(metrics);
                    delete list;
                }

                {
                    adjacency_list list(size, density, true);
                    incidence_matrix* matrix = new incidence_matrix(size, density, true);
                    edge_list edges(size, density, true);
                    populate_graphs(list, *matrix, edges, size, density, true, seed);
                    metrics.reset();
                    QueryPerformanceCounter(&start_time);
                    matrix->bellman_ford(source, 0, nullptr, nullptr, false, &metrics);
                    QueryPerformanceCounter(&end_time);
                    results.times[1] += elapsed_microseconds(start_time, end_time, frequency);
                    results.metrics[1].add(metrics);
                    delete matrix;
                }

                {
                    adjacency_list list(size, density, true);
                    incidence_matrix matrix(size, density, true);
                    edge_list* edges = new edge_list(size, density, true);
                    populate_graphs(list, matrix, *edges, size, density, true, seed);
                    metrics.reset();
                    QueryPerformanceCounter(&start_time);
                    edges->bellman_ford(source, 0, nullptr, nullptr, false, &metrics);
                    QueryPerformanceCounter(&end_time);
                    results.times[2] += elapsed_microseconds(start_time, end_time, frequency);
                    results.metrics[2].add(metrics);
                    delete edges;
                }
            }

            finalize_benchmark_results(results, number_of_tests);
            f.open(path, std::ios::app);
            write_benchmark_row(f, size, density, results);
            f.close();
        }
    }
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
    run_prim_benchmark();
}

void kruskal(){
    run_kruskal_benchmark();
}

void dijkstra(){
    run_dijkstra_benchmark();
}

void bellman(){
    run_bellman_benchmark();
}


