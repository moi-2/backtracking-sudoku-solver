#include <chrono>
#include <cstring>
#include <iostream>
#include <vector>

class sudokuSolver {
  private:
    char board[81];
    int backtrack_count = 0;

    // better
    bool row[9][10];
    bool col[9][10];
    bool box[3][3][10];

  public:
    sudokuSolver(const char b[81]) {
        std::memset(board, 0, sizeof(board));
        std::copy(b, b + sizeof(board), board);
        backtrack_count = 0;

        std::memset(row, false, sizeof(row));
        std::memset(col, false, sizeof(col));
        std::memset(box, false, sizeof(box));

        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                if (b[j + (i * 9)]) {
                    row[i][b[j + (i * 9)]] = true;
                    col[j][b[j + (i * 9)]] = true;
                    box[j / 3][i / 3][b[j + (i * 9)]] = true;
                }
            }
        }
    }

    bool solve_better(char x, char y) {
        if (x == 9) {
            x = 0;
            y += 1;
        }
        if (y == 9) {
            // this->print();
            return true;
        }
        if (board[x + (y * 9)] != 0) {

            if (solve_better(x + 1, y))
                return true;
        } else {
            // this->print();
            char b_x = (x / 3);
            char b_y = (y / 3);
            for (char i = 1; i < 10; i++) {
                if (!row[y][i] && !col[x][i] && !box[b_x][b_y][i]) {
                    row[y][i] = true;
                    col[x][i] = true;
                    box[b_x][b_y][i] = true;
                    board[x + (y * 9)] = i;
                    if (solve_better(x + 1, y))
                        return true;
                    row[y][i] = false;
                    col[x][i] = false;
                    box[b_x][b_y][i] = false;
                    board[x + (y * 9)] = 0;
                }
            }
        }
        backtrack_count++;
        return false;
    }

    bool solve(char position) {
        if (position == 81) {
            // this->print();
            return true;
        }
        if (board[position] != 0) {
            if (solve(position + 1))
                return true;
        } else {
            // this->print();
            for (char i = 1; i < 10; i++) {
                if (test_change(i, position)) {
                    board[position] = i;
                    if (solve(position + 1))
                        return true;
                    board[position] = 0;
                }
            }
        }
        backtrack_count++;
        return false;
    }

    inline bool look_left(char value, char position) {
        if (position % 9 == 0)
            return true;
        for (signed char i = position - 1; i >= position - (position % 9);
             i--) {
            if (board[i] == value)
                return false;
        }
        return true;
    }

    inline bool look_right(char value, char position) {
        if (position % 9 == 8)
            return true;
        for (char i = position + 1; i < (position / 9) * 9 + 9; i++) {
            if (board[i] == value)
                return false;
        }
        return true;
    }

    inline bool look_up(char value, char position) {
        if (position < 9)
            return true;
        for (signed char i = position - 9; i > 0; i -= 9) {
            if (board[i] == value)
                return false;
        }
        return true;
    }

    inline bool look_down(char value, char position) {
        if (position >= 72)
            return true;
        for (char i = position + 9; i < 81; i += 9) {
            if (board[i] == value)
                return false;
        }
        return true;
    }

    inline bool look_in_box(char value, char position) {
        char x;
        if (position % 9 < 3)
            x = 0;
        else if (position % 9 < 6)
            x = 1;
        else
            x = 2;
        char y;
        if (position < 27)
            y = 0;
        else if (position < 54)
            y = 1;
        else
            y = 2;

        char start = x * 3 + (y * 3 * 9);

        for (char i = 0; i < 3; i++) {
            if (start + i == position)
                continue;
            else if (board[start + i] == value)
                return false;
        }
        start += 9;
        for (char i = 0; i < 3; i++) {
            if (start + i == position)
                continue;
            else if (board[start + i] == value)
                return false;
        }
        start += 9;
        for (char i = 0; i < 3; i++) {
            if (start + i == position)
                continue;
            else if (board[start + i] == value)
                return false;
        }
        return true;
    }

    inline bool test_change(char value, char position) {
        if (!look_left(value, position) || !look_right(value, position) ||
            !look_up(value, position) || !look_down(value, position) ||
            !look_in_box(value, position))
            return false;
        return true;
    }

    void print() {
        for (int i = 0; i < 81; i++) {
            if (i % 9 == 0)
                std::cout << std::endl;
            std::cout << int(board[i]) << " ";
        }
        std::cout << std::endl
                  << "------------------- bt : " << backtrack_count;
    }
};

void test(sudokuSolver s, std::string label) {
    std::vector<std::chrono::duration<double>> duration_sum;

#define NUM_TEST 1000

    for (int i = 0; i < NUM_TEST; i++) {
        auto start = std::chrono::high_resolution_clock::now(); // Start time
        s.solve_better(0, 0);
        auto end = std::chrono::high_resolution_clock::
            now(); // End time
                   //
                   //     // Calculate duration in seconds
        duration_sum.push_back(end - start);
    }

    double sum = 0;
    for (auto it = duration_sum.begin(); it != duration_sum.end(); it++) {
        sum += it->count();
    }

    std::cout << "\naverage time for " << label << " solver for " << NUM_TEST
              << " tests : " << sum / NUM_TEST << std::endl;
}

int main(int argc, char* argv[]) {
    char board[81] = {
        // clang-format off
        2, 9, 0, 0, 0, 3, 0, 0, 6, 
        0, 5, 6, 2, 0, 9, 3, 0, 0, 
        0, 0, 7, 0, 6, 5, 0, 0, 2,
        5, 0, 0, 0, 0, 2, 4, 0, 0, 
        0, 2, 3, 0, 1, 0, 7, 5, 0,
        8, 0, 9, 5, 0, 0, 2, 3, 0,
        0, 0, 0, 0, 0, 1, 0, 7, 3,
        6, 1, 0, 0, 0, 4, 0, 2, 5,
        0, 0, 5, 0, 0, 0, 8, 1, 4,
        // clang-format on
    };
    char harder_board[81] = {
        // clang-format off
        0, 8, 7, 0, 2, 0, 0, 5, 0, 
        0, 0, 0, 0, 0, 6, 0, 0, 4, 
        2, 5, 0, 0, 0, 9, 0, 0, 0,
        3, 4, 5, 0, 0, 0, 0, 0, 0, 
        0, 0, 6, 0, 0, 0, 4, 0, 3,
        8, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 3, 9, 8, 0,
        0, 0, 9, 6, 5, 8, 3, 0, 0,
        5, 0, 0, 2, 9, 0, 6, 0, 0,
        // clang-format on
    };
    char blank_board[81] = {
        // clang-format off
        0, 0, 0, 0, 0, 0, 0, 0, 0, 
        0, 0, 0, 0, 0, 0, 0, 0, 0, 
        0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 
        0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0,
        // clang-format on
    };

    std::vector<std::chrono::duration<double>> duration_sum;

#define NUM_TEST 1000

    for (int i = 0; i < NUM_TEST; i++) {
        sudokuSolver s = sudokuSolver(harder_board);
        auto start = std::chrono::high_resolution_clock::now(); // Start time
        s.solve(0);
        auto end = std::chrono::high_resolution_clock::now(); // End time
                                                              //
                                                              // Calculate duration in seconds
        duration_sum.push_back(end - start);
    }

    double sum = 0;
    for (auto it = duration_sum.begin(); it != duration_sum.end(); it++) {
        sum += it->count();
    }

    std::cout << "\naverage time on 1st solver for " << NUM_TEST
              << " tests : " << sum / NUM_TEST << std::endl;

    duration_sum.clear();
    for (int i = 0; i < NUM_TEST; i++) {
        sudokuSolver s = sudokuSolver(harder_board);
        auto start = std::chrono::high_resolution_clock::now(); // Start time
        s.solve_better(0, 0);
        auto end = std::chrono::high_resolution_clock::now(); // End time
                                                              //
                                                              //     // Calculate duration in seconds
        duration_sum.push_back(end - start);
    }

    sum = 0;
    for (auto it = duration_sum.begin(); it != duration_sum.end(); it++) {
        sum += it->count();
    }

    std::cout << "\naverage time on 2st solver for " << NUM_TEST
              << " tests : " << sum / NUM_TEST << std::endl;
    return 1;
}
