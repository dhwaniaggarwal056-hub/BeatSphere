#ifndef MUSICLIBRARY_H
#define MUSICLIBRARY_H
#include <QFile>
#include "song.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cctype>

using namespace std;

// Helper functions
inline string lowerText(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return (char)tolower(c); });
    return s;
}

inline string trimText(string s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

inline vector<string> parseCSV(const string &line) {
    vector<string> result;
    string value;
    bool quoted = false;

    for (size_t i = 0; i < line.size(); i++) {
        char ch = line[i];

        if (ch == '"') {
            if (quoted && i + 1 < line.size() && line[i + 1] == '"') {
                value += '"';
                i++;
            } else {
                quoted = !quoted;
            }
        } else if (ch == ',' && !quoted) {
            result.push_back(trimText(value));
            value.clear();
        } else {
            value += ch;
        }
    }

    result.push_back(trimText(value));
    return result;
}

inline float parseRating(const string &value) {
    try {
        return stof(value);
    } catch (...) {
        return 0;
    }
}

// TRIE
class TrieNode {
public:
    map<char, TrieNode*> child;
    vector<int> songIndexes;

    ~TrieNode() {
        for (auto &p : child)
            delete p.second;
    }
};

// MUSIC LIBRARY
class MusicLibrary {
    vector<Song> songs;
    TrieNode *root;

    void collectTrie(TrieNode *node, vector<int> &out) const {
        if (!node) return;

        for (int idx : node->songIndexes)
            out.push_back(idx);

        for (auto &p : node->child)
            collectTrie(p.second, out);
    }

    void insertTrie(const string &title, int index) {
        TrieNode *node = root;

        for (char ch : title) {
            if (!node->child[ch])
                node->child[ch] = new TrieNode;

            node = node->child[ch];
            node->songIndexes.push_back(index);
        }
    }

    // MERGE SORT
    void mergeRange(vector<Song> &a, int left, int mid, int right)const {
        vector<Song> temp;
        int i = left, j = mid + 1;

        while (i <= mid && j <= right) {
            if (lowerText(a[i].title) <= lowerText(a[j].title))
                temp.push_back(a[i++]);
            else
                temp.push_back(a[j++]);
        }

        while (i <= mid) temp.push_back(a[i++]);
        while (j <= right) temp.push_back(a[j++]);

        for (int k = 0; k < (int)temp.size(); k++)
            a[left + k] = temp[k];
    }

    void mergeSortRange(vector<Song> &a, int left, int right)const {
        if (left >= right) return;

        int mid = left + (right - left) / 2;

        mergeSortRange(a, left, mid);
        mergeSortRange(a, mid + 1, right);
        mergeRange(a, left, mid, right);
    }

    // COUNTING SORT
    static void countingByPopularity(vector<Song> &a) {
        if (a.empty()) return;

        int maxVal = 0;

        for (const Song &s : a)
            maxVal = max(maxVal, max(0, s.popularity));

        vector<int> count(maxVal + 1, 0);

        for (const Song &s : a)
            count[max(0, s.popularity)]++;

        for (int i = 1; i <= maxVal; i++)
            count[i] += count[i - 1];

        vector<Song> output(a.size());

        for (int i = (int)a.size() - 1; i >= 0; i--) {
            int key = max(0, a[i].popularity);
            output[--count[key]] = a[i];
        }

        a.swap(output);
    }

    // RADIX SORT
    static void countingByDigit(vector<Song> &a, int exp) {
        vector<Song> output(a.size());
        int count[10] = {0};

        for (const Song &s : a)
            count[(s.id / exp) % 10]++;

        for (int i = 1; i < 10; i++)
            count[i] += count[i - 1];

        for (int i = (int)a.size() - 1; i >= 0; i--) {
            int digit = (a[i].id / exp) % 10;
            output[--count[digit]] = a[i];
        }

        a.swap(output);
    }
    // QUICK SORT BY RATING

    static int partitionRating(vector<Song> &a, int low, int high)
    {
        float pivot = a[high].rating;
        int i = low - 1;

        for (int j = low; j < high; j++)
        {
            if (a[j].rating <= pivot)
            {
                i++;
                swap(a[i], a[j]);
            }
        }

        swap(a[i + 1], a[high]);
        return i + 1;
    }

    static void quickSortRatingRange(vector<Song> &a, int low, int high)
    {
        if (low < high)
        {
            int pi = partitionRating(a, low, high);

            quickSortRatingRange(a, low, pi - 1);
            quickSortRatingRange(a, pi + 1, high);
        }
    }
    // BUCKET SORT BY DURATION

    static void bucketSortDuration(vector<Song> &a)
    {
        if (a.empty())
            return;

        int maxDuration = 0;

        for (const Song &s : a)
            maxDuration = max(maxDuration, s.duration);

        int bucketCount = min(10, (int)a.size());

        vector<vector<Song>> buckets(bucketCount);

        for (const Song &s : a)
        {
            int index = (int)((long long)max(0, s.duration)
                               * bucketCount / (maxDuration + 1));

            if (index >= bucketCount)
                index = bucketCount - 1;

            buckets[index].push_back(s);
        }

        for (auto &bucket : buckets)
        {
            for (int i = 1; i < (int)bucket.size(); i++)
            {
                Song key = bucket[i];
                int j = i - 1;

                while (j >= 0 && bucket[j].duration > key.duration)
                {
                    bucket[j + 1] = bucket[j];
                    j--;
                }

                bucket[j + 1] = key;
            }
        }

        a.clear();

        for (const auto &bucket : buckets)
        {
            for (const Song &s : bucket)
                a.push_back(s);
        }
    }
public:
    MusicLibrary() : root(new TrieNode) {}

    ~MusicLibrary() {
        delete root;
    }

    const vector<Song>& getSongs() const {
        return songs;
    }

    int size() const {
        return (int)songs.size();
    }
    void addSong(const Song &s) {
        songs.push_back(s);

        int idx = (int)songs.size() - 1;
        insertTrie(lowerText(s.title), idx);
    }
    // CSV DATASET LOADING

    bool loadDataset(const string &filename) {

        QFile file(QString::fromStdString(filename));

        if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
            return false;

        QByteArray firstLine = file.readLine();

        if (firstLine.isEmpty())
            return false;

        string line = firstLine.toStdString();

        vector<string> headers = parseCSV(line);
        map<string, int> col;

        for (int i = 0; i < (int)headers.size(); i++)
            col[lowerText(trimText(headers[i]))] = i;

        auto get = [&](const vector<string> &d,
                       const string &name) -> string {

            auto it = col.find(lowerText(name));

            if (it == col.end() || it->second >= (int)d.size())
                return "";

            return d[it->second];
        };

        songs.clear();

        delete root;
        root = new TrieNode;

        int loaded = 0;
        int skipped = 0;

        while (!file.atEnd()) {

            QByteArray csvLine = file.readLine();
            line = csvLine.toStdString();

            if (trimText(line).empty())
                continue;

            vector<string> d = parseCSV(line);

            try {

                Song s;

                s.id = loaded + 1;
                s.title = get(d, "Song-Name");
                s.artist = get(d, "Singer/Artists");
                s.genre = get(d, "Genre");
                s.album = get(d, "Album/Movie");
                s.rating = parseRating(get(d, "User-Rating"));
                s.trackId = get(d, "track_id");
                s.popularity = stoi(get(d, "popularity"));
                s.durationMs = stoll(get(d, "duration_ms"));
                s.duration = (int)(s.durationMs / 1000);

                s.explicitTrack =
                    lowerText(get(d, "explicit")) == "true";

                s.danceability = stof(get(d, "danceability"));
                s.energy = stof(get(d, "energy"));
                s.key = stoi(get(d, "key"));
                s.loudness = stof(get(d, "loudness"));
                s.mode = stoi(get(d, "mode"));
                s.speechiness = stof(get(d, "speechiness"));
                s.acousticness = stof(get(d, "acousticness"));
                s.instrumentalness = stof(get(d, "instrumentalness"));
                s.liveness = stof(get(d, "liveness"));
                s.valence = stof(get(d, "valence"));
                s.tempo = stof(get(d, "tempo"));
                s.timeSignature = stoi(get(d, "time_signature"));
                s.spotifyGenre = get(d, "Spotify-Genre");

                if (s.title.empty()) {
                    skipped++;
                    continue;
                }

                songs.push_back(s);

                int idx = (int)songs.size() - 1;
                insertTrie(lowerText(s.title), idx);

                loaded++;
            }
            catch (...) {
                skipped++;
            }
        }

        file.close();

        return !songs.empty();
    }


    // LINEAR SEARCH
    vector<Song> linearSearch(const string &field,
                              const string &query) const {
        vector<Song> result;
        string q = lowerText(trimText(query));

        for (const Song &s : songs) {
            string value = field == "title" ? s.title :
                               (field == "artist" ? s.artist :
                               (field == "album" ? s.album : s.genre));

            if (lowerText(value).find(q) != string::npos)
                result.push_back(s);
        }

        return result;
    }

    // BINARY SEARCH
    vector<Song> binarySearchTitle(const string &query) const {
        vector<Song> a = songs;

        sort(a.begin(), a.end(),
             [](const Song &x, const Song &y) {
                 return lowerText(x.title) < lowerText(y.title);
             });

        string q = lowerText(trimText(query));
        int lo = 0, hi = (int)a.size() - 1;

        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            string t = lowerText(a[mid].title);

            if (t == q)
                return {a[mid]};

            if (t < q)
                lo = mid + 1;
            else
                hi = mid - 1;
        }

        return {};
    }

    // TRIE AUTOCOMPLETE
    vector<Song> autocomplete(const string &prefix) const {
        string p = lowerText(trimText(prefix));
        TrieNode *node = root;

        for (char ch : p) {
            auto it = node->child.find(ch);

            if (it == node->child.end())
                return {};

            node = it->second;
        }

        vector<int> indexes;
        collectTrie(node, indexes);

        sort(indexes.begin(), indexes.end());

        indexes.erase(
            unique(indexes.begin(), indexes.end()),
            indexes.end()
            );

        vector<Song> result;

        for (int idx : indexes) {
            if (idx >= 0 && idx < (int)songs.size()) {
                result.push_back(songs[idx]);

                if (result.size() == 15)
                    break;
            }
        }

        return result;
    }

    // MERGE SORT BY TITLE
    void mergeSortTitles() {
        mergeSortRange(songs, 0, (int)songs.size() - 1);
    }

    // COUNTING SORT BY POPULARITY
    void countingSortPopularity() {
        countingByPopularity(songs);
    }

    // RADIX SORT BY ID
    void radixSortIDs() {
        if (songs.empty()) return;

        int mx = 0;

        for (const Song &s : songs)
            mx = max(mx, s.id);

        for (int exp = 1; mx / exp > 0; exp *= 10)
            countingByDigit(songs, exp);
    }

    bool getSongById(int id, Song &result) const {
        for (const Song &s : songs) {
            if (s.id == id) {
                result = s;
                return true;
            }
        }

        return false;
    }
    // SORTED COPIES FOR GUI

    vector<Song> sortByID() const
    {
        vector<Song> result = songs;
        int mx = 0;
        for (const Song &s : result) mx = max(mx, s.id);
        for (int exp = 1; mx / exp > 0; exp *= 10)
            countingByDigit(result, exp);
        return result;
    }

    // Playlist sorting: Quick Sort (highest rating first) or Bucket Sort
    static void sortList(vector<Song> &a, bool byDuration)
    {
        if (byDuration)
            bucketSortDuration(a);
        else
        {
            quickSortRatingRange(a, 0, (int)a.size() - 1);
            reverse(a.begin(), a.end());
        }
    }

    vector<Song> sortByTitle(bool descending = false) const
    {
        vector<Song> result = songs;

        mergeSortRange(result, 0, (int)result.size() - 1);

        if (descending)
            reverse(result.begin(), result.end());

        return result;
    }

    vector<Song> sortByRating(bool descending = false) const
    {
        vector<Song> result = songs;

        quickSortRatingRange(result, 0, (int)result.size() - 1);

        if (descending)
            reverse(result.begin(), result.end());

        return result;
    }

    vector<Song> sortByDuration(bool descending = false) const
    {
        vector<Song> result = songs;

        bucketSortDuration(result);

        if (descending)
            reverse(result.begin(), result.end());

        return result;
    }

    vector<Song> sortByPopularity(bool descending = false) const
    {
        vector<Song> result = songs;

        countingByPopularity(result);

        if (descending)
            reverse(result.begin(), result.end());

        return result;
    }
};

#endif

