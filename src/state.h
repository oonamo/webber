#ifndef _STATE_H
#define _STATE_H

#include "raylib.h"
#include <string>
#include <vector>

class State
{
private:
    float _time_of_last_bksp;
    float _time_of_last_move;
    bool _is_complete = false;
    size_t _cursor_pos;
    ;
    std::string _active_query;
    std::vector<std::string> _previous_queries;

public:
    State() = default;
    inline std::vector<std::string> &get_prev_query_ref()
    {
        return this->_previous_queries;
    };

    inline std::string &GetQueryRef() { return this->_active_query; };
    inline std::string GetQuery() const { return this->_active_query; };

    inline void AddFrameTime(float dt) { this->_time_of_last_bksp += dt; }

    inline void ResetBKSPTime() { this->_time_of_last_bksp = 0; }
    inline float GetBKSPTime() const { return this->_time_of_last_bksp; }

    inline void ResetMoveTime() { this->_time_of_last_move = 0; }
    inline float GetMoveTime() const { return this->_time_of_last_move; }

    void AddToQuery(char c) { _active_query.push_back(c); }
    void AddToQuery(char c, size_t pos) { _active_query.insert(pos, 1, c); }
    void AddToQuery(std::string s) { _active_query.append(s); }

    // TODO: Handle cursor_pos
    void PopQuery()
    {
        if (!this->_active_query.empty())
        {
            this->_active_query.pop_back();
        }
    }
    void PopQuery(size_t pos)
    {
        if (pos == this->_active_query.length())
        {
            TraceLog(LOG_DEBUG, "Removing last character %c",
                     this->_active_query[this->_active_query.length() - 1]);
            this->_active_query.pop_back();
            return;
        }

        if (!this->_active_query.empty() && pos - 1 >= 0 &&
            pos - 1 < this->_active_query.length())
        {
            TraceLog(LOG_DEBUG, "Removing character %c",
                     this->_active_query[pos - 1]);
            this->_active_query.erase(this->_active_query.begin() + pos - 1);
        }
    }

    void SetQuery(std::string query) { this->_active_query = query; }

    void RequestExit() { this->_is_complete = true; };

    bool ShouldExit() const { return this->_is_complete; }

    bool DidEnter() const { return this->_is_complete; }

    void SetCursorPos(size_t pos) { this->_cursor_pos = pos; }
    size_t GetCursorPos() const { return this->_cursor_pos; }
};

#endif // _STATE_H
