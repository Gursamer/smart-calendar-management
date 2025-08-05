#include "calendar.h"
#include <iostream>
#include <vector>
#include <string>

std::string get_day_name(unsigned int day) {
    std::vector<std::string> days = {
        "Invalid Day", "Saturday", "Sunday", "Monday", "Tuesday",
        "Wednesday", "Thursday", "Friday"
    };
    return (day < 1 || day > 7) ? days[0] : days[day];
}

// Appointmentclass 
Appointment::Appointment(unsigned int day, unsigned int start, unsigned int end, const std::string& title)
    : day(day), start(start), end(end), title(title) {
    if (start >= end) {
        std::cout << "Error: Start time must be earlier than end time." << std::endl;
    }
}

unsigned int Appointment::get_day() const {
    return day;
}

unsigned int Appointment::get_start() const {
    return start;
}

unsigned int Appointment::get_end() const {
    return end;
}

std::string Appointment::get_title() const {
    return title;
}

bool Appointment::conflict(const Appointment& other) const {
    return day == other.day && !(end <= other.start || start >= other.end);
}

// Calendarclass 
Calendar::Calendar() {}

Calendar::~Calendar() {
    for (unsigned int i = 0; i < appointments.size(); ++i) {
        delete appointments[i];
    }
}

void Calendar::add_appointment(unsigned int day, unsigned int start, unsigned int end, const std::string& title) {
    Appointment* new_appt = new Appointment(day, start, end, title);

    for (unsigned int i = 0; i < appointments.size(); ++i) {
        if (new_appt->conflict(*appointments[i])) {
            std::cout << "Error: Appointment conflicts with an existing appointment" << std::endl;
        delete new_appt;
            return;
       
       
       
        }
    }
    appointments.push_back(new_appt);
}

std::vector<Appointment*> Calendar::view_appointments(unsigned int day) {
    std::vector<Appointment*> result;
    for (unsigned int i = 0; i < appointments.size(); ++i) {
        if (appointments[i]->get_day() == day) {
            result.push_back(appointments[i]);
        }
    }


    return result;
}

std::vector<Appointment*> Calendar::conflicting_appointments(unsigned int day) {
    std::vector<Appointment*> conflicts;
    std::vector<Appointment*> day_appointments = view_appointments(day);

    for (unsigned int i = 0; i < day_appointments.size(); ++i) {
        for (unsigned int j = i + 1; j < day_appointments.size(); ++j) {
        if (day_appointments[i]->conflict(*day_appointments[j])) {
            bool already_in_conflicts = false;

        for (unsigned int k = 0; k < conflicts.size(); ++k) {
        if (conflicts[k] == day_appointments[i] || conflicts[k] == day_appointments[j]) {
             already_in_conflicts = true;
                        break;
                   
             }
                }

                if (!already_in_conflicts) {
                    conflicts.push_back(day_appointments[i]);
                    conflicts.push_back(day_appointments[j]);
                }
            }
        }
    }
    return conflicts;
}


