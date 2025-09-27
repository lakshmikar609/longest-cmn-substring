#include <iostream>
#include <vector>
#include <string>
#include <iomanip>


template <typename T>
std::basic_string<T> findLongestCommonSubstring(const std::basic_string<T>& first_string,
                                                const std::basic_string<T>& second_string) {
    int first_length = static_cast<int>(first_string.size());
    int second_length = static_cast<int>(second_string.size());

    
    std::vector<std::vector<int>> table_grid(first_length + 1, std::vector<int>(second_length + 1, 0));

    int max_common = 0;        
    int end_pos_in_first = 0;  

   
    int row = 1;
    while (row <= first_length) {
        int col = 1;
        while (col <= second_length) {
            if (first_string[row - 1] == second_string[col - 1]) {
                table_grid[row][col] = table_grid[row - 1][col - 1] + 1;
                if (table_grid[row][col] > max_common) {
                    max_common = table_grid[row][col];
                    end_pos_in_first = row;
                }
            } else {
               
                table_grid[row][col] = 0;
            }
            ++col;
        }
        ++row;
    }

   
    std::cout << "Comparison Matrix:\n  ";
    int col = 0;
    while (col < second_length) {
        std::cout << std::setw(3) << second_string[col];
        ++col;
    }
    std::cout << "\n";

    row = 0;
    while (row <= first_length) {
        if (row > 0) std::cout << first_string[row - 1] << " ";
        else std::cout << "  ";

        col = 0;
        while (col <= second_length) {
            std::cout << std::setw(3) << table_grid[row][col];
            ++col;
        }
        std::cout << "\n";
        ++row;
    }

    
    if (max_common == 0) return std::basic_string<T>();
    return first_string.substr(end_pos_in_first - max_common, max_common);
}

int main() {
    std::string first_string, second_string;

    
    std::cout << "Provide the first sequence (single token): ";
    if (!(std::cin >> first_string)) {
        std::cerr << "Input failure for first sequence.\n";
        return 1;
    }

    std::cout << "Provide the second sequence (single token): ";
    if (!(std::cin >> second_string)) {
        std::cerr << "Input failure for second sequence.\n";
        return 1;
    }

    
    if (first_string.size() != second_string.size()) {
        std::cout << "Mismatch: both entries must contain the same number of characters.\n";
        return 1;
    }

    
    std::string shared = findLongestCommonSubstring(first_string, second_string);

    
    std::cout << "\nLongest contiguous match found: " << (shared.empty() ? "(none)" : shared) << "\n";
    std::cout << "Match length: " << shared.size() << "\n";

    return 0;
}
