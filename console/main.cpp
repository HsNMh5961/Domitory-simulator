#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include "../core/UniversityError.h"
#include "../core/UniversitySystem.h"
#include "../core/Employee.h"

namespace {
std::string ask(const std::string& label) {
    std::cout << label; std::string line;
    if (!std::getline(std::cin, line)) { std::cout << "\nInput closed. Exiting safely.\n"; std::exit(0); }
    return line;
}
void printMenu() {
    std::cout << "\n=== SRTTU Lavizan - University Intake System (Phase 2) ===\n"
              << "1. Register Student\n2. Add / Replace Documents\n3. Confirm / Reject Student\n"
              << "4. Search & List Students\n5. Build & Show Sections\n6. Major Report\n"
              << "7. Dormitory Allocation Report (Employee Login)\n0. Exit\n";
}
void registerStudentMenu(UniversitySystem& system) {
    std::string id=ask("National id (10 digits): "), name=ask("Full name: ");
    std::string gender=ask("Gender (M/F): "), phone=ask("Phone (09xxxxxxxxx): "), rank=ask("Rank: ");
    for (int i=0;i<Major::MAJOR_COUNT;++i) { const Major& m=system.getMajor(i);
        std::cout << m.getCode() << " - " << m.getName() << " (capacity " << m.getCapacity() << ")\n"; }
    std::string major=ask("Major code: "); std::string dorm=ask("Wants dormitory? (Y/N): ");
    bool wants=(dorm=="Y"||dorm=="y");
    system.registerStudent(id,name,gender,phone,rank,major,wants);
    std::cout << "Student registered. Submit both documents before confirmation.\n";
}
void documentMenu(UniversitySystem& system) {
    std::string id=ask("Student national id: ");
    std::cout << "1. National card\n2. Diploma\n";
    std::string type=ask("Document type: ");
    if (type=="1") system.addNationalCard(id,ask("National card number (10 digits): "));
    else if (type=="2") {
        std::string average=ask("Diploma average (0-20): "), year=ask("Graduation year: ");
        std::size_t used=0; double a=std::stod(average,&used);
        if (used!=average.size()) throw InvalidInputError("Invalid average value.");
        std::size_t yused=0; int y=std::stoi(year,&yused);
        if (yused!=year.size()) throw InvalidInputError("Invalid graduation year.");
        system.addDiploma(id,a,y);
    } else std::cout << "Invalid document type.\n";
    std::cout << "Document saved. Its validity is checked during confirmation.\n";
}
void confirmRejectMenu(UniversitySystem& system) {
    std::string c=ask("(C)onfirm or (R)eject? ");
    if(c=="C"||c=="c") std::cout << "Confirmed. Student id: " << system.confirmStudent(ask("National id: ")) << "\n";
    else if(c=="R"||c=="r") { system.rejectStudent(ask("National id: ")); std::cout << "Student rejected.\n"; }
    else std::cout << "Invalid choice.\n";
}
void searchListMenu(UniversitySystem& system) {
    std::string c=ask("(S)earch by national id or (L)ist all? ");
    if(c=="S"||c=="s") { const Student& s=system.searchByNationalId(ask("National id: ")); std::cout<<s<<"\n"<<s.getDocumentsSummary()<<"\n"; }
    else if(c=="L"||c=="l") for(int i=0;i<system.getStudentCount();++i) std::cout<<system.getStudent(i)<<"\n";
    else std::cout<<"Invalid choice.\n";
}
void sectionsMenu(UniversitySystem& system) {
    system.buildSections();
    if(!system.getSectionCount()) { std::cout<<"No confirmed students.\n"; return; }
    for(int i=0;i<system.getSectionCount();++i) { const Section& s=system.getSection(i);
        std::cout<<"\nSection "<<s.getId()<<" ("<<s.getCount()<<" students)\n";
        for(int j=0;j<s.getCount();++j) std::cout<<"  "<<s.getStudent(j)<<"\n"; }
}
void majorReportMenu(const UniversitySystem& system) {
    for(int i=0;i<Major::MAJOR_COUNT;++i) { MajorReport r=system.getMajorReport(i);
        std::cout<<r.code<<" - "<<r.name<<" | Capacity: "<<r.capacity<<" | Confirmed: "<<r.confirmedCount;
        if(r.confirmedCount) std::cout<<" | Avg rank: "<<std::fixed<<std::setprecision(2)<<r.averageRank<<" | Best rank: "<<r.bestRank;
        else std::cout<<" | Avg rank: - | Best rank: -";
        std::cout<<"\n";
    }
}
void dormMenu(UniversitySystem& system) {
    Employee admin("0000000000","System Administrator","09000000000","ADMIN-01","admin");
    if(!admin.authenticate(ask("Employee password: "))) throw OperationError("Authentication failed.");
    system.assignDormitories();
    const Dormitory* dorms[2]={&system.getBoysDormitory(),&system.getGirlsDormitory()};
    for(int d=0;d<2;++d) { const Dormitory& dorm=*dorms[d];
        std::cout<<"\n"<<dorm.getName()<<" | Residents: "<<dorm.getResidentCount()<<"/"<<Dormitory::CAPACITY
                 <<" | Waitlist: "<<dorm.getWaitlistCount()<<"\n";
        for(int i=0;i<dorm.getResidentCount();++i) std::cout<<"  [ACCEPTED] "<<dorm.getResident(i)<<"\n";
        for(int i=0;i<dorm.getWaitlistCount();++i) std::cout<<"  [WAITLIST] "<<dorm.getWaitlisted(i)<<"\n";
    }
}
}
int main() {
    UniversitySystem system;
    while(true) { printMenu(); std::string c=ask("Choose an option: ");
        try {
            if(c=="1") registerStudentMenu(system);
            else if(c=="2") documentMenu(system);
            else if(c=="3") confirmRejectMenu(system);
            else if(c=="4") searchListMenu(system);
            else if(c=="5") sectionsMenu(system);
            else if(c=="6") majorReportMenu(system);
            else if(c=="7") dormMenu(system);
            else if(c=="0") { std::cout<<"Goodbye!\n"; return 0; }
            else std::cout<<"Invalid option.\n";
        } catch(const UniversityError& e) { std::cout<<"Error: "<<e.getMessage()<<"\n"; }
          catch(const std::exception& e) { std::cout<<"Input error: "<<e.what()<<"\n"; }
    }
}
