#include "mapset.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <iterator>

std::string to_lowercase(const std::string& str) {
    std::string result;
    std::ranges::transform(str, std::back_inserter(result), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return result;
}

std::set<std::string> load_stopwords(std::istream& stopwords) {
    std::set<std::string> result;
    std::transform(std::istream_iterator<std::string>{stopwords},
                   std::istream_iterator<std::string>{},
                   std::inserter(result, result.end()), to_lowercase);
    return result;
}

std::map<std::string, int> count_words(std::istream& document,
                                       const std::set<std::string>& stopwords) {
    std::map<std::string, int> counts;
    std::for_each(std::istream_iterator<std::string>{document},
                  std::istream_iterator<std::string>{},
                  [&](const std::string& w) {
                      std::string word = to_lowercase(w);
                      if (!stopwords.contains(word)) {
                          ++counts[word];
                      }
                  });
    return counts;
}

void output_word_counts(const std::map<std::string, int>& word_counts,
                        std::ostream& output) {
    for (const auto& [word, count] : word_counts) {
        output << word << ' ' << count << '\n';
    }
}
