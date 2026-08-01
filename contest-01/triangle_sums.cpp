#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>
#include <unordered_map>

int main() {
    long long N, T;
    std::cin >> N >> T;

    std::vector<std::tuple<long long, long long, long long, long long>> alliances(T);
    for (long long i = 0; i < T; ++i) {
        long long a, b, c, s;
        std::cin >> a >> b >> c >> s;
        alliances[i] = std::make_tuple(a, b, c, s);
    }

    std::vector<long long> degree(N + 1, 0);

    for (long long i = 0; i < T; ++i) {
        long long a, b, c;
        std::tie(a, b, c, std::ignore) = alliances[i];
        degree[a]++;
        degree[b]++;
        degree[c]++;
    }

    std::vector<std::pair<long long, long long>> degree_with_index;
    for (long long i = 1; i <= N; ++i) {
        degree_with_index.emplace_back(-degree[i], i);
    }
    std::sort(degree_with_index.begin(), degree_with_index.end());

    long long A = degree_with_index[0].second;
    long long B = degree_with_index[1].second;
    long long C = degree_with_index[2].second;
    long long D = degree_with_index[3].second;

    long long sum_ABC;
    long long sum_ABD;
    long long sum_ACD;
    long long sum_BCD;

    for (const auto& [a, b, c, s] : alliances) {
        if ((a == A && b == B && c == C) || (b == A && a == B && c = C) || (a == A && b == C && c == B) || (b == A && c == C && a == B) || (c == A && b == C && a == B)
         || (c == A && a == C && b == B)) {
            sum_ABC = s;
        }
        if ((a == D && b == B && c == C) || (b == D && a == B && c = C) || (a == D && b == C && c == B) || (b == D && c == C && a == B) || (c == D && b == C && a == B)
        || (c == D && a == C && b == B)) {
            sum_BCD = s;
        }
        if ((a == A && b == D && c == C) || (b == A && a == D && c = C) || (a == A && b == C && c == D) || (b == A && c == C && a == D) || (c == A && b == C && a == D)
        || (c == A && a == C && b == D)) {
            sum_ACD = s;
        }
                }

    }
    
    long long sum_ABC = sum_map[std::to_string(A) + "," + std::to_string(B) + "," + std::to_string(C)];
    long long sum_ABD = sum_map[std::to_string(A) + "," + std::to_string(B) + "," + std::to_string(D)];
    long long sum_ACD = sum_map[std::to_string(A) + "," + std::to_string(C) + "," + std::to_string(D)];
    long long sum_BCD = sum_map[std::to_string(B) + "," + std::to_string(C) + "," + std::to_string(D)];

    long long sumS = sum_ABC + sum_ABD + sum_ACD + sum_BCD;

    if (sumS % 3 != 0) {
        std::cout << "Impossible";
        return 0;
    }

    std::vector<long long> values(N + 1, 0);
    values[A] = sumS / 3 - sum_BCD;
    values[B] = sumS / 3 - sum_ACD;
    values[C] = sumS / 3 - sum_ABD;
    values[D] = sumS / 3 - sum_ABC;

    if(values[A] == values[B] || values[A] == values[C] || values[A] == values[D] || values[C] == values[B] || values[D] == values[B] || values[C] == values[D]){
        std::cout << "Impossible";
        return 0;
    }

    for (const auto& [a, b, c, s] : alliances) {
        if ((a == A && b == B) || (b == A && a == B)) {
            if (!values[c]) {
                values[c] = s - values[B] - values[A];
            }
        }
        if ((a == A && c == B) || (c == A && a == B)) {
            if (!values[c]) {
                values[c] = s - values[B] - values[A];
            }
        }
        if ((c == A && b == B) || (b == A && c == B)) {
            if (!values[c]) {
                values[c] = s - values[B] - values[A];
            }
        }

    }

    bool ispossible = true;
    for (const auto& [a, b, c, s] : alliances) {
        if (values[a] + values[b] + values[c] != s || (values[a] == values[b]) || (values[b] == values[c]) || (values[a] == values[c])
        || (values[a] == 0) || (values[b] == 0) || (values[c] == 0)) {
            ispossible = false;
            break;
        }
    }

    std::vector<long long> v2(values);

    std::sort(values.begin(), values.end());

    for(long long i = 1; i <= N; ++i){
        if(values[i] != i){
            ispossible = false;
            break;
        }
    }

    if (ispossible) {
        std::cout << "Possible\n";
        for (long long i = 1; i < v2.size(); ++i) {
            std::cout << v2[i] << " ";
        }
    } else {
        std::cout << "Impossible";
    }
}
