#include <cassert>
#include <cstdio>
#include <iostream>
#include "UniversitySystem.h"
#include "UniversityError.h"
int main() {
    UniversitySystem system;
    system.registerStudent("0000000001", "Student 1", "M", "09123456789", "1", "11", true);
    bool blocked = false;
    try { system.confirmStudent("0000000001"); } catch (const OperationError&) { blocked = true; }
    assert(blocked);
    system.addNationalCard("0000000001", "9999999999");
    system.addDiploma("0000000001", 11.5, 1403);
    blocked = false;
    try { system.confirmStudent("0000000001"); } catch (const OperationError&) { blocked = true; }
    assert(blocked);
    system.addNationalCard("0000000001", "0000000001");
    system.addDiploma("0000000001", 18.5, 1405);
    system.confirmStudent("0000000001");
    for (int i = 2; i <= 21; ++i) {
        char id[11]; std::snprintf(id, sizeof(id), "%010d", i);
        system.registerStudent(id, "Student", "M", "09123456789", std::to_string(i), "11", true);
        system.addNationalCard(id, id); system.addDiploma(id, 16.0, 1404); system.confirmStudent(id);
    }
    assert(system.getStudentCount() == 21);
    system.buildSections(); assert(system.getSectionCount() == 2);
    assert(system.getSection(0).getId() == "11-A");
    system.assignDormitories();
    assert(system.getBoysDormitory().getResidentCount() == 20);
    assert(system.getBoysDormitory().getWaitlistCount() == 1);
    UniversitySystem copied(system);
    copied.addDiploma("0000000001", 12.0, 1404);
    assert(system.searchByNationalId("0000000001").getDocumentsSummary().find("18.5") != std::string::npos);
    UniversitySystem assigned; assigned = copied; assert(assigned.getStudentCount() == 21);
    std::cout << "Phase 2 smoke tests passed.\n";
}
