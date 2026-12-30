
#ifndef PLAYLISTMANAGER_H
#define PLAYLISTMANAGER_H

#include "MYplaylist.h"

#include <map>
#include <memory>
#include <fstream>
#include <string>
#include <vector>

#include <QString>
#include <QStandardPaths>
#include <QDir>

using namespace std;

class PlaylistManager
{
public:

    static QString filePath()
    {
        QString folder =
            QStandardPaths::writableLocation(
                QStandardPaths::AppDataLocation
                );

        QDir().mkpath(folder);

        return folder + "/playlists.txt";
    }

    static bool savePlaylists(
        const map<QString, unique_ptr<Playlist>> &playlists)
    {
        ofstream file(filePath().toStdString());

        if (!file.is_open())
            return false;

        for (const auto &entry : playlists)
        {
            file << entry.first.toStdString() << "\n";

            vector<Song> songs = entry.second->toVector();

            for (const Song &s : songs)
                file << s.id << "\n";

            file << -1 << "\n";
        }

        file.close();
        return true;
    }

    static void loadPlaylists(
        map<QString, unique_ptr<Playlist>> &playlists,
        const vector<Song> &library)
    {
        ifstream file(filePath().toStdString());

        if (!file.is_open())
            return;

        string name;

        while (getline(file, name))
        {
            if (name.empty())
                continue;

            auto playlist = make_unique<Playlist>();

            int id;

            while (file >> id && id != -1)
            {
                for (const Song &s : library)
                {
                    if (s.id == id)
                    {
                        playlist->add(s);
                        break;
                    }
                }
            }

            file.ignore(10000, '\n');

            playlists[QString::fromStdString(name)] =
                move(playlist);
        }

        file.close();
    }
};

#endif
