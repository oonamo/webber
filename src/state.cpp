#include "state.h"

std::vector<std::string> &State::get_prev_query_ref()
{
    return this->_previous_queries;
};

std::string &State::GetQueryRef() { return this->_active_query; };
std::string State::GetQuery() const { return this->_active_query; };

void State::AddFrameTime(float dt) { this->_time_of_last_bksp += dt; }

void State::ResetBKSPTime() { this->_time_of_last_bksp = 0; }
float State::GetBKSPTime() const { return this->_time_of_last_bksp; }

void State::ResetMoveTime() { this->_time_of_last_move = 0; }
float State::GetMoveTime() const { return this->_time_of_last_move; }

void State::AddToQuery(char c) { _active_query.push_back(c); }
void State::AddToQuery(char c, size_t pos) { _active_query.insert(pos, 1, c); }
void State::AddToQuery(std::string s) { _active_query.append(s); }

// TODO: Handle cursor_pos
void State::PopQuery()
{
    if (!this->_active_query.empty())
    {
        this->_active_query.pop_back();
    }
}
void State::PopQuery(size_t pos)
{
    if (pos == this->_active_query.length())
    {
        this->_active_query.pop_back();
        return;
    }

    if (!this->_active_query.empty() && pos - 1 >= 0 &&
        pos - 1 < this->_active_query.length())
    {
        this->_active_query.erase(this->_active_query.begin() + pos - 1);
    }
}

void State::SetQuery(std::string query) { this->_active_query = query; }

void State::RequestExit() { this->_is_complete = true; };

bool State::ShouldExit() const { return this->_is_complete; }

bool State::DidEnter() const { return this->_is_complete; }

void State::SetCursorPos(size_t pos) { this->_cursor_pos = pos; }
size_t State::GetCursorPos() const { return this->_cursor_pos; }
