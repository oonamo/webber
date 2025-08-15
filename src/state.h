#ifndef _STATE_H
#define _STATE_H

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
    std::vector<std::string> &get_prev_query_ref();
    std::string &GetQueryRef();
    std::string GetQuery() const;

    void AddFrameTime(float dt);
    void ResetBKSPTime();
    float GetBKSPTime() const;

    void ResetMoveTime();
    float GetMoveTime() const;

    void AddToQuery(char c);
    void AddToQuery(char c, size_t pos);
    void AddToQuery(std::string s);

    void PopQuery();
    void PopQuery(size_t pos);

    void SetQuery(std::string query);

    void RequestExit();

    bool ShouldExit() const;

    bool DidEnter() const;

    void SetCursorPos(size_t pos);
    size_t GetCursorPos() const;
};

#endif // _STATE_H
