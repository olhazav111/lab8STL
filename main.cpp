#include <iostream>
#include <array>
#include <vector>
#include <deque>
#include <string>

#include "Student.h"

template <typename T, std::size_t N1, std::size_t N2>
std::array<T, N1 + N2> mergeSorted(const std::array<T, N1>& a,
                                   const std::array<T, N2>& b) {
    std::array<T, N1 + N2> result{};

    auto itA = a.begin();
    auto itB = b.begin();
    auto itR = result.begin();

    while (itA != a.end() && itB != b.end()) {
        if (*itA < *itB) {
            *itR++ = *itA++;
        } else {
            *itR++ = *itB++;
        }
    }

    while (itA != a.end()) *itR++ = *itA++;
    while (itB != b.end()) *itR++ = *itB++;

    return result;
}

template <typename T, typename Predicate>
void split(const std::vector<T>& vec,
           std::vector<T>& group1,
           std::vector<T>& group2,
           Predicate pred) {

    group1.clear();
    group2.clear();

    for (auto it = vec.begin(); it != vec.end(); ++it) {
        if (pred(*it))
            group1.push_back(*it);
        else
            group2.push_back(*it);
    }
}

template <typename T>
bool isPalindrome(const std::deque<T>& dq) {
    if (dq.empty()) return true;

    auto front = dq.begin();
    auto back  = dq.end();
    --back;

    while (front != back && std::next(front) != back) {
        if (!(*front == *back))
            return false;

        ++front;
        --back;
    }
    return true;
}

template <typename Container>
void print(const std::string& label, const Container& c) {
    std::cout << label << ": [ ";
    for (auto it = c.begin(); it != c.end(); ++it)
        std::cout << *it << " ";
    std::cout << "]" << std::endl;
}

int main() {

    std::cout << "===== Task 1: Merge =====" << std::endl;

    std::array<int, 4> a1{1, 3, 7, 9};
    std::array<int, 4> a2{2, 4, 6, 8};
    print("A1", a1);
    print("A2", a2);
    print("Merged", mergeSorted(a1, a2));

    std::array<Student, 2> s1{Student{"Alice", 70}, Student{"Bob", 85}};
    std::array<Student, 2> s2{Student{"Carol", 75}, Student{"Dave", 92}};
    print("S1", s1);
    print("S2", s2);
    print("Merged", mergeSorted(s1, s2));

    std::cout << "===== Task 2: Split =====" << std::endl;

    std::vector<int> nums{1,2,3,4,5,6,7,8,9,10};
    std::vector<int> evens, odds;

    split(nums, evens, odds, [](int x) { return x % 2 == 0; });

    print("Original", nums);
    print("Evens", evens);
    print("Odds", odds);

    std::cout << "===== Task 3: Palindrome =====" << std::endl;

    std::deque<int> dq1{1,2,3,2,1};
    print("Deque", dq1);
    std::cout << (isPalindrome(dq1) ? "YES" : "NO") << std::endl;

    std::deque<std::string> dq2{"abc","def","abc"};
    print("Deque", dq2);
    std::cout << (isPalindrome(dq2) ? "YES" : "NO") << std::endl;

    return 0;
}