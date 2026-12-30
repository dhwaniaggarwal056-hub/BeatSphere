
#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "song.h"
#include <vector>

using namespace std;

class Playlist
{
    struct Node
    {
        Song data;
        Node *next, *prev;

        Node(const Song &s) : data(s), next(this), prev(this) {}
    };

    Node *head = nullptr;
    Node *current = nullptr;
    bool repeatMode = true;

public:

    ~Playlist()
    {
        clear();
    }

    bool empty() const
    {
        return head == nullptr;
    }

    // ADD SONG

    void add(const Song &s)
    {
        Node *n = new Node(s);

        if (!head)
        {
            head = current = n;
        }
        else
        {
            Node *tail = head->prev;

            tail->next = n;
            n->prev = tail;

            n->next = head;
            head->prev = n;
        }
    }

    // REMOVE SONG

    bool remove(int id)
    {
        if (!head)
            return false;

        Node *p = head;

        do
        {
            if (p->data.id == id)
            {
                if (p->next == p)
                {
                    head = current = nullptr;
                }
                else
                {
                    p->prev->next = p->next;
                    p->next->prev = p->prev;

                    if (head == p)
                        head = p->next;

                    if (current == p)
                        current = p->next;
                }

                delete p;
                return true;
            }

            p = p->next;

        } while (p != head);

        return false;
    }

    // NEXT SONG

    bool next(Song &s)
    {
        if (!current)
            return false;

        if (!repeatMode && current->next == head)
            return false;

        current = current->next;
        s = current->data;

        return true;
    }

    // PREVIOUS SONG

    bool previous(Song &s)
    {
        if (!current)
            return false;

        if (!repeatMode && current == head)
            return false;

        current = current->prev;
        s = current->data;

        return true;
    }

    // CURRENT SONG

    bool now(Song &s) const
    {
        if (!current)
            return false;

        s = current->data;
        return true;
    }

    // REPEAT MODE

    void setRepeat(bool enabled)
    {
        repeatMode = enabled;
    }

    // CLEAR PLAYLIST

    void clear()
    {
        if (!head)
            return;

        Node *p = head->next;

        while (p != head)
        {
            Node *n = p->next;
            delete p;
            p = n;
        }

        delete head;

        head = current = nullptr;
    }

    // CONVERT TO VECTOR FOR GUI DISPLAY

    vector<Song> toVector() const
    {
        vector<Song> v;

        if (!head)
            return v;

        Node *p = head;

        do
        {
            v.push_back(p->data);
            p = p->next;

        } while (p != head);

        return v;
    }
};

#endif
