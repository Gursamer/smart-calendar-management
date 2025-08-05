#ifndef CALENDAR_H
#define CALENDAR_H

#include <string>
#include <vector>

class Appointment {
private:
    unsigned int day;
    unsigned int start;
    unsigned int end;
    std::string title;

public:
    Appointment(unsigned int day, unsigned int start, unsigned int end, const std::string& title);

    unsigned int get_day() const;
    unsigned int get_start() const;
    unsigned int get_end() const;
    std::string get_title() const;

    bool conflict(const Appointment& other) const;
};

class Calendar {
private:
    std::vector<Appointment*> appointments;

public:
    Calendar();
    ~Calendar();

    void add_appointment(unsigned int day, unsigned int start, unsigned int end, const std::string& title);
    std::vector<Appointment*> view_appointments(unsigned int day);
    std::vector<Appointment*> conflicting_appointments(unsigned int day);
};

#endif

