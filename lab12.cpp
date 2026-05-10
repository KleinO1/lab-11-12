#include <iostream>
#include <string>
#include <vector>

struct Event {
    int time;
    std::string text;
};

class TimeIterator {
public:
    TimeIterator(std::vector<Event>::const_iterator current,
                 std::vector<Event>::const_iterator end,
                 int from,
                 int to)
            : current(current), end(end), from(from), to(to) {
        skip();
    }

    const Event& operator*() const {
        return *current;
    }

    TimeIterator& operator++() {
        ++current;
        skip();
        return *this;
    }

    bool operator!=(const TimeIterator& other) const {
        return current != other.current;
    }

private:
    std::vector<Event>::const_iterator current;
    std::vector<Event>::const_iterator end;
    int from;
    int to;

    void skip() {
        while (current != end && (current->time < from || current->time > to)) {
            ++current;
        }
    }
};

int main() {
    std::vector<Event> events;

    events.push_back({9, "подъём"});
    events.push_back({10, "пара"});
    events.push_back({13, "обед"});
    events.push_back({15, "лабораторная"});
    events.push_back({18, "дорога домой"});
    events.push_back({21, "отдых"});

    int from = 0;
    int to = 0;

    std::cout << "Все события:" << std::endl;

    for (std::vector<Event>::const_iterator it = events.begin(); it != events.end(); ++it) {
        std::cout << it->time << ":00 - " << it->text << std::endl;
    }

    std::cout << std::endl;
    std::cout << "Начало интервала: ";
    std::cin >> from;

    std::cout << "Конец интервала: ";
    std::cin >> to;

    TimeIterator begin(events.begin(), events.end(), from, to);
    TimeIterator finish(events.end(), events.end(), from, to);

    std::cout << "События в интервале:" << std::endl;

    bool found = false;

    for (TimeIterator it = begin; it != finish; ++it) {
        const Event& event = *it;
        std::cout << event.time << ":00 - " << event.text << std::endl;
        found = true;
    }

    if (!found) {
        std::cout << "Событий в этом интервале нет" << std::endl;
    }

    return 0;
}