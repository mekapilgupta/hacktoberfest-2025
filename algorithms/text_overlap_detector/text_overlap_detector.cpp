#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <cmath>

using namespace std;

class TextOverlapDetector {
public:
    // Calculate overlapping score between two strings
    static double calculateOverlapScore(const string& text1, const string& text2) {
        if (text1.empty() || text2.empty()) {
            return 0.0;
        }
        
        // Convert to lowercase for case-insensitive comparison
        string lowerText1 = toLowerCase(text1);
        string lowerText2 = toLowerCase(text2);
        
        // Calculate n-gram based overlap
        double ngramScore = calculateNGramOverlap(lowerText1, lowerText2, 2);
        
        // Calculate character frequency overlap (cosine similarity)
        double freqScore = calculateCharFrequencyOverlap(lowerText1, lowerText2);
        
        // Calculate common substring ratio
        double substringScore = calculateCommonSubstringRatio(lowerText1, lowerText2);
        
        // Weighted average of all scores
        return (ngramScore * 0.4 + freqScore * 0.3 + substringScore * 0.3);
    }
    
private:
    // Convert string to lowercase
    static string toLowerCase(const string& text) {
        string result = text;
        transform(result.begin(), result.end(), result.begin(),
                  [](unsigned char c) { return tolower(c); });
        return result;
    }
    
    // Calculate n-gram overlap between texts
    static double calculateNGramOverlap(const string& text1, const string& text2, int n) {
        auto ngrams1 = getNGrams(text1, n);
        auto ngrams2 = getNGrams(text2, n);
        
        if (ngrams1.empty() && ngrams2.empty()) {
            return 0.0;
        }
        
        unordered_set<string> intersection;
        unordered_set<string> unionSet;
        
        // Find intersection
        for (const auto& ngram : ngrams1) {
            if (ngrams2.find(ngram) != ngrams2.end()) {
                intersection.insert(ngram);
            }
        }
        
        // Build union
        unionSet.insert(ngrams1.begin(), ngrams1.end());
        unionSet.insert(ngrams2.begin(), ngrams2.end());
        
        return unionSet.empty() ? 0.0 : static_cast<double>(intersection.size()) / unionSet.size();
    }
    
    // Get n-grams from text
    static unordered_set<string> getNGrams(const string& text, int n) {
        unordered_set<string> ngrams;
        if (text.length() < static_cast<size_t>(n)) {
            return ngrams;
        }
        
        for (size_t i = 0; i <= text.length() - n; ++i) {
            ngrams.insert(text.substr(i, n));
        }
        
        return ngrams;
    }
    
    // Calculate character frequency overlap using cosine similarity
    static double calculateCharFrequencyOverlap(const string& text1, const string& text2) {
        auto freq1 = getCharFrequency(text1);
        auto freq2 = getCharFrequency(text2);
        
        double dotProduct = 0.0;
        double magnitude1 = 0.0;
        double magnitude2 = 0.0;
        
        // Dot product and magnitude for freq1
        for (const auto& pair : freq1) {
            char ch = pair.first;
            double f1 = pair.second;
            double f2 = 0.0;
            if (freq2.find(ch) != freq2.end()) {
                f2 = freq2.at(ch);
            }
            dotProduct += f1 * f2;
            magnitude1 += f1 * f1;
        }
        
        // Magnitude for freq2
        for (const auto& pair : freq2) {
            double f2 = pair.second;
            magnitude2 += f2 * f2;
        }
        
        if (magnitude1 == 0.0 || magnitude2 == 0.0) {
            return 0.0;
        }
        
        return dotProduct / (sqrt(magnitude1) * sqrt(magnitude2));
    }
    
    // Get character frequency map (ignoring spaces)
    static unordered_map<char, double> getCharFrequency(const string& text) {
        unordered_map<char, int> count;
        unordered_map<char, double> frequency;

        // Count non-space characters
        for (char ch : text) {
            if (ch != ' ') {
                count[ch]++;
            }
        }

        // Total number of non-space characters
        int total = 0;
        for (const auto& pair : count) {
            total += pair.second;
        }

        // Compute normalized frequencies
        if (total > 0) {
            for (const auto& pair : count) {
                frequency[pair.first] = static_cast<double>(pair.second) / total;
            }
        }

        return frequency;
    }
    
    // Calculate common substring ratio
    static double calculateCommonSubstringRatio(const string& text1, const string& text2) {
        string common = longestCommonSubstring(text1, text2);
        size_t maxLen = max(text1.length(), text2.length());
        return maxLen == 0 ? 0.0 : static_cast<double>(common.length()) / maxLen;
    }
    
    // Find longest common substring
    static string longestCommonSubstring(const string& text1, const string& text2) {
        size_t m = text1.length();
        size_t n = text2.length();
        
        if (m == 0 || n == 0) {
            return "";
        }
        
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        int maxLength = 0;
        int endingIndex = 0;
        
        for (size_t i = 1; i <= m; ++i) {
            for (size_t j = 1; j <= n; ++j) {
                if (text1[i - 1] == text2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                    if (dp[i][j] > maxLength) {
                        maxLength = dp[i][j];
                        endingIndex = i;
                    }
                } else {
                    dp[i][j] = 0;
                }
            }
        }
        
        if (maxLength == 0) {
            return "";
        }
        
        return text1.substr(endingIndex - maxLength, maxLength);
    }
};

int main() {
    // Example usage with "Twinkle Twinkle Little Star"
    string text1 = "twinkle twinkle little star";
    string text2 = "twinkle little star how i wonder";
    
    cout << "Text 1: \"" << text1 << "\"" << endl;
    cout << "Text 2: \"" << text2 << "\"" << endl;
    
    double overlapScore = TextOverlapDetector::calculateOverlapScore(text1, text2);
    
    cout << "\nOverlap Score: " << overlapScore << endl;
    
    // Another example
    string text3 = "the quick brown fox jumps over the lazy dog";
    string text4 = "a quick brown dog jumps over the lazy fox";
    
    cout << "\n--- Another Example ---" << endl;
    cout << "Text 3: \"" << text3 << "\"" << endl;
    cout << "Text 4: \"" << text4 << "\"" << endl;
    
    double overlapScore2 = TextOverlapDetector::calculateOverlapScore(text3, text4);
    
    cout << "\nOverlap Score: " << overlapScore2 << endl;
    
    return 0;
}