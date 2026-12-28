class Solution {
public:
    string encode(const vector<string>& strs) {
        size_t total = strs.size();

        for (const auto& s : strs) {
            total += s.size();
        }

        string res;
        res.reserve(total);

        for (const auto& s : strs) {
            res.push_back(static_cast<char>(s.size()));
            res.append(s);
        }

        return res;
    }

    vector<string> decode(const string& encoded) {
        vector<string> res;
        size_t i = 0;

        while (i < encoded.size()) {
            size_t len = static_cast<unsigned char>(encoded[i++]);

            res.emplace_back(encoded, i, len);

            i += len;
        }

        return res;
    }
};