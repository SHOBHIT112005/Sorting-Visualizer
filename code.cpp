#include <SFML/Graphics.hpp>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <string>
#include <iostream>
#include <optional>

// Constants
const unsigned int WINDOW_WIDTH = 1280;
const unsigned int WINDOW_HEIGHT = 720;

// Forward declarations
void renderArray(sf::RenderWindow &window, const std::vector<int>& arr, int highlightedIndex = -1, int completedIndex = -1);
void finishAnimation(sf::RenderWindow &window, const std::vector<int>& arr, const sf::Font& font, const std::string& sortName);
void bubbleSort(std::vector<int>& arr, sf::RenderWindow &window, const sf::Font& font);
void insertionSort(std::vector<int>& arr, sf::RenderWindow &window, const sf::Font& font);
void mergeSort(std::vector<int>& arr, int left, int right, sf::RenderWindow &window, const sf::Font& font);
void merge(std::vector<int>& arr, int left, int mid, int right, sf::RenderWindow &window, const sf::Font& font);
void heapSort(std::vector<int>& arr, sf::RenderWindow &window, const sf::Font& font);
void heapify(std::vector<int>& arr, int n, int i, sf::RenderWindow &window, const sf::Font& font);
std::vector<int> generateArray(int size);
void displayUi(sf::RenderWindow &window, const sf::Font& font, const std::string& currentStatus);
void processEvents(sf::RenderWindow& window);


int main() {
    sf::RenderWindow window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Sorting Visualizer");
    window.setFramerateLimit(120);
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    sf::Font font;
    if (!font.openFromFile("arial.ttf")) {
        std::cerr << "Error: Could not load font 'arial.ttf'." << std::endl;
        return -1;
    }

    int arraySize = 100;
    std::vector<int> array = generateArray(arraySize);
    std::string currentStatus = "Press a key to start sorting";

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                currentStatus = "";
                if (keyPressed->code == sf::Keyboard::Key::N) {
                    array = generateArray(arraySize);
                    currentStatus = "New array generated";
                } else if (keyPressed->code == sf::Keyboard::Key::Up) {
                    arraySize = std::min(500, arraySize + 20);
                    array = generateArray(arraySize);
                    currentStatus = "Array size increased";
                } else if (keyPressed->code == sf::Keyboard::Key::Down) {
                    arraySize = std::max(10, arraySize - 20);
                    array = generateArray(arraySize);
                    currentStatus = "Array size decreased";
                } else if (keyPressed->code == sf::Keyboard::Key::B) {
                    bubbleSort(array, window, font);
                    currentStatus = "Bubble Sort Complete";
                } else if (keyPressed->code == sf::Keyboard::Key::I) {
                    insertionSort(array, window, font);
                    currentStatus = "Insertion Sort Complete";
                } else if (keyPressed->code == sf::Keyboard::Key::M) {
                    mergeSort(array, 0, static_cast<int>(array.size()) - 1, window, font);
                    currentStatus = "Merge Sort Complete";
                } else if (keyPressed->code == sf::Keyboard::Key::H) {
                    heapSort(array, window, font);
                    currentStatus = "Heap Sort Complete";
                }
            }
        }

        window.clear(sf::Color(30, 30, 40));
        renderArray(window, array);
        displayUi(window, font, currentStatus);
        window.display();
    }
    return 0;
}

void renderArray(sf::RenderWindow &window, const std::vector<int>& arr, int highlightedIndex, int completedIndex) {
    float barWidth = static_cast<float>(WINDOW_WIDTH) / arr.size();
    sf::RectangleShape bar;
    bar.setOutlineThickness(1.f);
    bar.setOutlineColor(sf::Color(10, 10, 10));

    for (size_t i = 0; i < arr.size(); ++i) {
        bar.setSize({barWidth, static_cast<float>(arr[i])});
        bar.setPosition({i * barWidth, WINDOW_HEIGHT - static_cast<float>(arr[i])});

        if (static_cast<int>(i) == highlightedIndex) {
            bar.setFillColor(sf::Color::Red);
        } else if (static_cast<int>(i) <= completedIndex) {
            bar.setFillColor(sf::Color::Green);
        } else {
            bar.setFillColor(sf::Color::Cyan);
        }
        window.draw(bar);
    }
}

// Renders ALL text UI elements.
void displayUi(sf::RenderWindow &window, const sf::Font& font, const std::string& currentStatus) {
    sf::Text statusText(font, currentStatus, 24);
    statusText.setFillColor(sf::Color::White);
    statusText.setPosition({15.f, 10.f});

    sf::Text menuText(font, "N: New array | Up/Down: Change array size | B: Bubble Sort | I: Insertion Sort | M: Merge Sort | H: Heap Sort", 16);
    menuText.setFillColor(sf::Color(200, 200, 200));
    menuText.setPosition({15.f, 45.f});

    window.draw(statusText);
    window.draw(menuText);
}

std::vector<int> generateArray(int size) {
    std::vector<int> arr(size);
    for (int &num : arr) {
        num = 10 + std::rand() % (WINDOW_HEIGHT - 100);
    }
    return arr;
}

void processEvents(sf::RenderWindow& window) {
    while (const auto event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
    }
}

void finishAnimation(sf::RenderWindow &window, const std::vector<int>& arr, const sf::Font& font, const std::string& sortName) {
    for (size_t i = 0; i < arr.size(); ++i) {
        processEvents(window);
        if (!window.isOpen()) return;
        
        window.clear(sf::Color(30, 30, 40));
        renderArray(window, arr, -1, static_cast<int>(i));
        displayUi(window, font, sortName + " - Complete!");
        window.display();
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
}

void bubbleSort(std::vector<int>& arr, sf::RenderWindow &window, const sf::Font& font) {
    for (size_t i = 0; i < arr.size() - 1; i++) {
        for (size_t j = 0; j < arr.size() - i - 1; j++) {
            processEvents(window);
            if (!window.isOpen()) return;
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
            }
            window.clear(sf::Color(30, 30, 40));
            renderArray(window, arr, static_cast<int>(j + 1), static_cast<int>(arr.size() - i - 1));
            displayUi(window, font, "Bubble Sort");
            window.display();
        }
    }
    finishAnimation(window, arr, font, "Bubble Sort");
}

void insertionSort(std::vector<int>& arr, sf::RenderWindow &window, const sf::Font& font) {
    for (size_t i = 1; i < arr.size(); i++) {
        int key = arr[i];
        int j = static_cast<int>(i) - 1;
        while (j >= 0 && arr[j] > key) {
            processEvents(window);
            if (!window.isOpen()) return;
            arr[j + 1] = arr[j];
            j--;
            window.clear(sf::Color(30, 30, 40));
            renderArray(window, arr, j + 1, static_cast<int>(i));
            displayUi(window, font, "Insertion Sort");
            window.display();
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        arr[j + 1] = key;
    }
    finishAnimation(window, arr, font, "Insertion Sort");
}

void merge(std::vector<int>& arr, int left, int mid, int right, sf::RenderWindow &window, const sf::Font& font) {
    std::vector<int> leftSub(arr.begin() + left, arr.begin() + mid + 1);
    std::vector<int> rightSub(arr.begin() + mid + 1, arr.begin() + right + 1);
    int i = 0, j = 0, k = left;
    while (i < leftSub.size() && j < rightSub.size()) {
        processEvents(window);
        if (!window.isOpen()) return;
        arr[k++] = (leftSub[i] <= rightSub[j]) ? leftSub[i++] : rightSub[j++];
        window.clear(sf::Color(30, 30, 40));
        renderArray(window, arr, k - 1);
        displayUi(window, font, "Merge Sort");
        window.display();
    }
    while (i < leftSub.size()) {
        processEvents(window);
        if (!window.isOpen()) return;
        arr[k++] = leftSub[i++];
        window.clear(sf::Color(30, 30, 40));
        renderArray(window, arr, k - 1);
        displayUi(window, font, "Merge Sort");
        window.display();
    }
    while (j < rightSub.size()) {
        processEvents(window);
        if (!window.isOpen()) return;
        arr[k++] = rightSub[j++];
        window.clear(sf::Color(30, 30, 40));
        renderArray(window, arr, k - 1);
        displayUi(window, font, "Merge Sort");
        window.display();
    }
}

void mergeSort(std::vector<int>& arr, int left, int right, sf::RenderWindow &window, const sf::Font& font) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid, window, font);
    mergeSort(arr, mid + 1, right, window, font);
    merge(arr, left, mid, right, window, font);
    if (left == 0 && right == static_cast<int>(arr.size()) - 1) {
        finishAnimation(window, arr, font, "Merge Sort");
    }
}

void heapify(std::vector<int>& arr, int n, int i, sf::RenderWindow &window, const sf::Font& font) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;
    if (largest != i) {
        processEvents(window);
        if (!window.isOpen()) return;
        std::swap(arr[i], arr[largest]);
        window.clear(sf::Color(30, 30, 40));
        renderArray(window, arr, largest);
        displayUi(window, font, "Heap Sort");
        window.display();
        heapify(arr, n, largest, window, font);
    }
}

void heapSort(std::vector<int>& arr, sf::RenderWindow &window, const sf::Font& font) {
    int n = arr.size();
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i, window, font);
    }
    for (int i = n - 1; i > 0; i--) {
        processEvents(window);
        if (!window.isOpen()) return;
        std::swap(arr[0], arr[i]);
        heapify(arr, i, 0, window, font);
    }
    finishAnimation(window, arr, font, "Heap Sort");
}
