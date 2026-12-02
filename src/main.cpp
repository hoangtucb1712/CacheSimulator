#include "BackingStore.hpp"
#include "Cache.hpp"
#include "Exceptions.hpp"
#include "PolicyFactory.hpp"
#include <iostream>
#include <limits>
#include <memory>
#include <string>

int main() {
    try {
        BackingStore backingStore;

        if (!backingStore.loadFromFile("data/backing_store.txt")) {
            backingStore.put("student", "Hoang");
            backingStore.put("age", "20");
            backingStore.put("score", "9.5");
            backingStore.put("academy", "Military Technical Academy");
        }

        std::size_t capacity = 0;
        std::cout << "Nhap dung luong Cache (vi du 3): ";
        if (!(std::cin >> capacity) || capacity == 0) {
            std::cout << "Capacity khong hop le.\n";
            return 1;
        }

        std::string policyName;
        std::cout << "Chon policy (LRU/LFU/FIFO): ";
        std::cin >> policyName;

        auto policy = PolicyFactory::createPolicy(policyName);
        Cache cache(capacity, std::move(policy), backingStore);

        int choice = -1;
        do {
            std::cout << "\n========== CACHE SIMULATOR ==========\n"
                      << "1. PUT - Them/cap nhat du lieu\n"
                      << "2. GET - Tim du lieu theo Key\n"
                      << "3. Xoa Key khoi Cache\n"
                      << "4. Hien thi Cache\n"
                      << "5. Hien thi BackingStore\n"
                      << "6. Xem thong ke\n"
                      << "7. Dat lai thong ke\n"
                      << "8. Luu BackingStore ra file\n"
                      << "0. Thoat\n"
                      << "Lua chon: ";

            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Vui long nhap lua chon bang so.\n";
                continue;
            }

            try {
                std::string key, value;
                switch (choice) {
                case 1:
                    std::cout << "Nhap Key: ";
                    std::getline(std::cin >> std::ws, key);
                    std::cout << "Nhap Value: ";
                    std::getline(std::cin, value);
                    cache.put(key, value);
                    std::cout << "PUT thanh cong.\n";
                    break;
                case 2:
                    std::cout << "Nhap Key can tim: ";
                    std::getline(std::cin >> std::ws, key);
                    if (cache.get(key, value))
                        std::cout << "Value = " << value << '\n';
                    break;
                case 3:
                    std::cout << "Nhap Key can xoa khoi Cache: ";
                    std::getline(std::cin >> std::ws, key);
                    std::cout << (cache.remove(key) ? "Da xoa khoi Cache.\n"
                                                    : "Khong tim thay Key trong Cache.\n");
                    break;
                case 4:
                    cache.display();
                    break;
                case 5:
                    backingStore.display();
                    break;
                case 6:
                    cache.displayStatistics();
                    break;
                case 7:
                    cache.resetStatistics();
                    std::cout << "Da dat lai thong ke.\n";
                    break;
                case 8:
                    std::cout << (backingStore.saveToFile("data/backing_store.txt")
                                  ? "Da luu du lieu.\n" : "Khong the ghi file.\n");
                    break;
                case 0:
                    backingStore.saveToFile("data/backing_store.txt");
                    std::cout << "Da luu du lieu. Ket thuc.\n";
                    break;
                default:
                    std::cout << "Lua chon khong hop le.\n";
                }
            } catch (const std::exception& ex) {
                std::cout << "Loi: " << ex.what() << '\n';
            }
        } while (choice != 0);

    } catch (const std::exception& ex) {
        std::cerr << "Khong the khoi tao chuong trinh: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
