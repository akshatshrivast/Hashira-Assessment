#include <iostream>
#include <vector>
#include <stdexcept>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

int main() {
    try {
        json data;
        std::cin >> data;

        int n = data.at("keys").at("n");
        int k = data.at("keys").at("k");

        auto roots_json = data.at("roots");
        if (!roots_json.is_array()) {
            std::cerr << "Error: roots is not an array" << std::endl;
            return 1;
        }
        std::vector<int> roots;
        for (auto& r : roots_json) {
            roots.push_back(r.get<int>());
        }
        if (roots.size() != n) {
            std::cerr << "Error: roots array size does not match n" << std::endl;
            return 1;
        }

        if (n < k) {
            std::cerr << "Error: not enough roots" << std::endl;
            return 1;
        }

        std::vector<int> poly;
        poly.push_back(1);
        for (int r : roots) {
            std::vector<int> new_poly(poly.size() + 1, 0);
            for (int j = 0; j < poly.size(); j++) {
                new_poly[j] += -r * poly[j];
                new_poly[j+1] += poly[j];
            }
            poly = new_poly;
        }

        std::cout << "[";
        for (int i = 0; i < k; i++) {
            int index = n - i;
            std::cout << poly[index];
            if (i != k - 1) {
                std::cout << ", ";
            }
        }
        std::cout << "]" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
