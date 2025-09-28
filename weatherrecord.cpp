// K.R. Mangalam University - Assignment 1
// Data Structures
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <iomanip>
#include <chrono>

// Using a struct for the record, simple and easy
struct WeatherRecord {
    std::string date;
    std::string city;
    double temp;
    int year;
};

class WeatherDB {
private:
    std::vector<std::vector<double>> weather_grid;
    
    // maps to get index from name/year
    std::map<std::string, int> city_map;
    std::map<int, int> year_map;

    // lists to get name/year from index
    std::vector<std::string> cities;
    std::vector<int> years;

public:
    // Constructor to setup the database
    WeatherDB(const std::vector<int>& year_list, const std::vector<std::string>& city_list) {
        years = year_list;
        cities = city_list;

        for (int i = 0; i < years.size(); ++i) {
            year_map[years[i]] = i;
        }
        for (int i = 0; i < cities.size(); ++i) {
            city_map[cities[i]] = i;
        }
        
        // Initialize the grid with a null value
        weather_grid.resize(years.size());
        for(int i=0; i < years.size(); ++i) {
            weather_grid[i].resize(cities.size(), -999.0);
        }
    }

    void add_temp(WeatherRecord record) {
        if (year_map.count(record.year) && city_map.count(record.city)) {
            int row = year_map[record.year];
            int col = city_map[record.city];
            weather_grid[row][col] = record.temp;
        } else {
            std::cout << "ERROR: could not add record for invalid city or year.\n";
        }
    }

    void get_temp(const std::string& city, int year) {
        if (city_map.count(city) && year_map.count(year)) {
            double temp = weather_grid[year_map[year]][city_map[city]];
            // std::cout << "Found temp: " << temp << std::endl; // debug print
            if (temp < -900.0) { // Check for the null value
                std::cout << "No data for " << city << " in " << year << ".\n";
            } else {
                std::cout << "Temp for " << city << " in " << year << " was: " << temp << " C\n";
            }
        } else {
            std::cout << "Invalid city or year requested.\n";
        }
    }
    
    // sets a record back to the null value
    void remove_record(const std::string& city, int year) {
        if (city_map.count(city) && year_map.count(year)) {
            weather_grid[year_map[year]][city_map[city]] = -999.0;
            std::cout << "Data for " << city << " (" << year << ") removed.\n";
        }
    }

    void show_access_methods(const std::string& city, int year) {
        int r = year_map[year];
        int c = city_map[city];
        int num_cols = cities.size();
        int num_rows = years.size();

        std::cout << "\n--- Access Calculations for " << city << ", " << year << " ---" << std::endl;
        std::cout << "Row-Major offset: (row * num_cols + col) = " << (r * num_cols + c) << std::endl;
        std::cout << "Column-Major offset: (col * num_rows + row) = " << (c * num_rows + r) << std::endl;
    }

    void compare_access_speed() {
        double temp_sum = 0.0;

        auto start = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < years.size(); ++i) {
            for (int j = 0; j < cities.size(); ++j) {
                temp_sum += weather_grid[i][j];
            }
        }
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::micro> row_time = end - start;

        temp_sum = 0.0;
        start = std::chrono::high_resolution_clock::now();
        for (int j = 0; j < cities.size(); ++j) {
            for (int i = 0; i < years.size(); ++i) {
                temp_sum += weather_grid[i][j];
            }
        }
        end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::micro> col_time = end - start;

        std::cout << "\n--- Traversal Speed Test ---" << std::endl;
        std::cout << "Row-wise traversal took: " << row_time.count() << " us.\n";
        std::cout << "Column-wise traversal took: " << col_time.count() << " us.\n";
    }

    void print_grid() {
        std::cout << "\n--- Current Weather Grid ---" << std::endl;
        std::cout << std::left << std::setw(10) << "Year";
        for (const auto& c : cities) {
            std::cout << std::setw(12) << c;
        }
        std::cout << "\n" << std::string(10 + 12 * cities.size(), '-') << std::endl;

        for (int i = 0; i < years.size(); ++i) {
            std::cout << std::left << std::setw(10) << years[i];
            for (int j = 0; j < cities.size(); ++j) {
                if (weather_grid[i][j] < -900.0) {
                    std::cout << std::setw(12) << "---";
                } else {
                    std::cout << std::fixed << std::setprecision(1) << std::setw(12) << weather_grid[i][j];
                }
            }
            std::cout << std::endl;
        }
    }

    void print_analysis() {
        std::cout << "\n--- Complexity ---" << std::endl;
        std::cout << "Space: O(Rows * Cols) because of the grid." << std::endl;
        std::cout << "Time for insert/delete/get: O(1) for the grid access, but O(logN) for the map lookup first." << std::endl;
    }

};

int main() {
    std::vector<int> year_range = {2023, 2024, 2025};
    std::vector<std::string> city_names = {"Delhi", "Mumbai", "Kolkata", "Chennai"};

    WeatherDB db(year_range, city_names);

    db.add_temp({ "15-06-2024", "Delhi", 41.5, 2024 });
    db.add_temp({ "15-06-2024", "Mumbai", 32.0, 2024 });
    db.add_temp({ "01-01-2025", "Kolkata", 22.5, 2025 });

    db.print_grid();

    // let's try getting some data
    std::cout << "\n--- Data Retrieval ---" << std::endl;
    db.get_temp("Mumbai", 2024);
    db.get_temp("Delhi", 2025); // this one is missing

    // Now adding more data and removing some
    db.add_temp({ "20-09-2023", "Chennai", 35.1, 2023 });
    db.add_temp({ "20-09-2023", "Delhi", 38.2, 2023 });
    
    std::cout << "\n--- After Adding/Removing ---" << std::endl;
    db.remove_record("Mumbai", 2024);

    db.print_grid();

    db.show_access_methods("Chennai", 2023);

    db.compare_access_speed();
    db.print_analysis();

    return 0;
}