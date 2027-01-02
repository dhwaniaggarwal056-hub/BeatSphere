
#ifndef RECOMMENDATIONSYSTEM_H
#define RECOMMENDATIONSYSTEM_H

#include <functional>
#include "musiclibrary.h"

#include <vector>
#include <algorithm>
#include <cmath>
#include <queue>

using namespace std;

class RecommendationSystem
{
    const vector<Song> *songs;

    vector<vector<int>> graph;
    bool built = false;

    // ORIGINAL SIMILARITY ALGORITHM

    float similarity(const Song &a, const Song &b) const
    {
        float score = 0;

        if (lowerText(a.genre) == lowerText(b.genre))
            score += 0.35f;

        if (lowerText(a.artist).find(lowerText(b.artist)) != string::npos ||
            lowerText(b.artist).find(lowerText(a.artist)) != string::npos)
            score += 0.20f;

        float audioDiff =
            (fabs(a.energy - b.energy) +
             fabs(a.danceability - b.danceability) +
             fabs(a.valence - b.valence)) / 3.0f;

        score += 0.45f * (1.0f - min(1.0f, audioDiff));

        return score;
    }

    int indexById(int id) const
    {
        for (int i = 0; i < (int)songs->size(); i++)
        {
            if ((*songs)[i].id == id)
                return i;
        }

        return -1;
    }

public:

    explicit RecommendationSystem(const vector<Song> &library)
        : songs(&library), graph(library.size())
    {
    }

    // BUILD SONG RELATIONSHIP GRAPH

    void buildGraph()
    {
        int n = (int)songs->size();

        graph.assign(n, vector<int>());

        for (int i = 0; i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                if (similarity((*songs)[i], (*songs)[j]) >= 0.68f)
                {
                    graph[i].push_back(j);
                    graph[j].push_back(i);
                }
            }
        }

        built = true;
    }

    // GRAPH TRAVERSAL: BFS (closest links first) or DFS (follow one chain)

    vector<pair<Song, float>> traverse(int songId, bool depthFirst)
    {
        vector<pair<Song, float>> results;
        if (!built) buildGraph();
        int start = indexById(songId);
        if (start < 0) return results;

        vector<bool> visited(songs->size(), false);
        deque<int> pending{start};   // used as a queue (BFS) or stack (DFS)
        visited[start] = true;

        while (!pending.empty() && results.size() < 20)
        {
            int u = depthFirst ? pending.back() : pending.front();
            if (depthFirst) pending.pop_back(); else pending.pop_front();

            if (u != start)
                results.push_back({(*songs)[u],
                                   similarity((*songs)[start], (*songs)[u])});

            // DFS pushes neighbours in reverse so the first one is visited first
            vector<int> next = graph[u];
            if (depthFirst) reverse(next.begin(), next.end());

            for (int v : next)
                if (!visited[v]) { visited[v] = true; pending.push_back(v); }
        }
        return results;
    }

    // GET TOP 10 RECOMMENDATIONS FOR ONE SONG

    vector<pair<Song, float>> getRecommendations(int songId) const
    {
        vector<pair<Song, float>> results;

        int idx = indexById(songId);

        if (idx < 0)
            return results;

        vector<pair<float, int>> ranked;

        for (int i = 0; i < (int)songs->size(); i++)
        {
            if (i != idx)
            {
                ranked.push_back({
                    similarity((*songs)[idx], (*songs)[i]), i
                });
            }
        }

        sort(ranked.begin(), ranked.end(),
             greater<pair<float, int>>());

        int limit = min(10, (int)ranked.size());

        for (int i = 0; i < limit; i++)
        {
            results.push_back({
                (*songs)[ranked[i].second],
                ranked[i].first
            });
        }

        return results;
    }

    // MADE FOR YOU - PLAYLIST BASED RECOMMENDATIONS

    vector<pair<Song, float>> getPlaylistRecommendations(
        const vector<Song> &playlistSongs) const
    {
        vector<pair<Song, float>> results;

        if (playlistSongs.empty())
            return results;

        vector<pair<float, int>> ranked;

        for (int i = 0; i < (int)songs->size(); i++)
        {
            const Song &candidate = (*songs)[i];

            // Skip songs already present in the playlist

            bool alreadyPresent = false;

            for (const Song &p : playlistSongs)
            {
                if (p.id == candidate.id)
                {
                    alreadyPresent = true;
                    break;
                }
            }

            if (alreadyPresent)
                continue;

            // Calculate average similarity with playlist songs

            float totalSimilarity = 0;

            for (const Song &p : playlistSongs)
            {
                totalSimilarity += similarity(candidate, p);
            }

            float averageSimilarity =
                totalSimilarity / playlistSongs.size();

            ranked.push_back({averageSimilarity, i});
        }

        // Sort by highest similarity

        sort(ranked.begin(), ranked.end(),
             greater<pair<float, int>>());

        // Return top 10 songs

        int limit = min(10, (int)ranked.size());

        for (int i = 0; i < limit; i++)
        {
            results.push_back({
                (*songs)[ranked[i].second],
                ranked[i].first
            });
        }

        return results;
    }
};

#endif
