#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include "../core/UniversityError.h"
#include "../core/UniversitySystem.h"

namespace {

// Reads one full line; exits safely if input is closed (no infinite loop)
std::string ask(const std::string& label) {
    std::cout << label;
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << "\nInput closed. Exiting safely.\n";
        std::exit(0);
    }
    return line;
}

void printMenu() {
    std::cout << "\n=== SRTTU Lavizan - University Intake System (405) ===\n"
              << "1. Register Student\n"
              << "2. Confirm / Reject Student\n"
              << "3. Search & List Students\n"
              << "4. Build & Show Sections\n"
              << "5. Major Report\n"
              << "0. Exit\n";
}

void registerStudentMenu(UniversitySystem& system) {
    std::string nationalId = ask("National id (10 digits): ");
    std::string name = ask("Full name: ");
    std::string gender = ask("Gender (M/F): ");
    std::string phone = ask("Phone (09xxxxxxxxx): ");
    std::string rank = ask("Rank: ");

    std::cout << "Majors:\n";
    for (int i = 0; i < Major::MAJOR_COUNT; ++i) {
        const Major& m = system.getMajor(i);
        std::cout << "  " << m.getCode() << " - " << m.getName() << " (capacity " << m.getCapacity() << ")\n";
    }
    std::string major = ask("Major code: ");

    system.registerStudent(nationalId, name, gender, phone, rank, major);
    std::cout << "Student registered successfully (status: Registered).\n";
}

void confirmRejectMenu(UniversitySystem& system) {
    std::string choice = ask("(C)onfirm or (R)eject? ");
    if (choice == "C" || choice == "c") {
        std::string id = system.confirmStudent(ask("National id: "));
        std::cout << "Confirmed. Student id: " << id << "\n";
    } else if (choice == "R" || choice == "r") {
        system.rejectStudent(ask("National id: "));
        std::cout << "Student rejected.\n";
    } else {
        std::cout << "Invalid choice.\n";
    }
}

void searchListMenu(UniversitySystem& system) {
    std::string choice = ask("(S)earch by national id or (L)ist all? ");
    if (choice == "S" || choice == "s") {
        std::cout << system.searchByNationalId(ask("National id: ")) << "\n";
    } else if (choice == "L" || choice == "l") {
        if (system.getStudentCount() == 0) {
            std::cout << "No students registered yet.\n";
        }
        for (int i = 0; i < system.getStudentCount(); ++i) {
            std::cout << system.getStudent(i) << "\n";
        }
    } else {
        std::cout << "Invalid choice.\n";
    }
}

void sectionsMenu(UniversitySystem& system) {
    system.buildSections();
    if (system.getSectionCount() == 0) {
        std::cout << "No confirmed students, so no sections were created.\n";
        return;
    }
    for (int i = 0; i < system.getSectionCount(); ++i) {
        const Section& section = system.getSection(i);
        std::cout << "\nSection " << section.getId() << " (" << section.getCount() << " students)\n";
        for (int j = 0; j < section.getCount(); ++j) {
            std::cout << "  " << section.getStudent(j) << "\n";
        }
    }
}

void majorReportMenu(const UniversitySystem& system) {
    for (int i = 0; i < Major::MAJOR_COUNT; ++i) {
        MajorReport r = system.getMajorReport(i);
        std::cout << r.code << " - " << r.name << " | Capacity: " << r.capacity
                  << " | Confirmed: " << r.confirmedCount;
        if (r.confirmedCount > 0) {
            std::cout << " | Avg rank: " << std::fixed << std::setprecision(2) << r.averageRank
                      << " | Best rank: " << r.bestRank;
        } else {
            std::cout << " | Avg rank: - | Best rank: -";
        }
        std::cout << "\n";
    }
}

}  // namespace

int main() {
    UniversitySystem system;

    while (true) {
        printMenu();
        std::string choice = ask("Choose an option: ");
        try {
            if (choice == "1") registerStudentMenu(system);
            else if (choice == "2") confirmRejectMenu(system);
            else if (choice == "3") searchListMenu(system);
            else if (choice == "4") sectionsMenu(system);
            else if (choice == "5") majorReportMenu(system);
            else if (choice == "0") {
                std::cout << "Goodbye!\n";
                return 0;
            } else {
                std::cout << "Invalid option. Please enter a number from the menu.\n";
            }
        } catch (const UniversityError& e) {
            std::cout << "Error: " << e.getMessage() << "\n";
        }
    }
}
