#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <string>
#include <optional>
#include <vector>
#include <sstream>
#include <iomanip>
#include <fstream>

using namespace std;
using namespace sf;

// Screen States
enum class ScreenState {
    LoginMenu, Login, RegisterMenu, RegisterPatient, RegisterDoctor, RegisterAdmin,
    PatientDashboard, PatientActionScreen, PatientViewData, PatientBookAppt,
    DoctorDashboard, DoctorActionScreen, DoctorViewData, DoctorPrescScreen,
    AdminDashboard, AdminActionScreen, AdminViewData
};

// --- GUI Helper Classes ---
class Label {
    Text text;
public:
    Label(float x, float y, string str, const Font& f, int size = 20, Color color = Color::Black) : text(f) {
        text.setString(str); text.setCharacterSize(size); text.setFillColor(color); text.setPosition({ x, y });
    }
    void draw(RenderWindow& window) { window.draw(text); }
    void setString(string str) { text.setString(str); }
    void setPosition(Vector2f pos) { text.setPosition(pos); }
};

class TextBox {
    RectangleShape box; Text text; bool isSelected; string inputString;
public:
    TextBox(float x, float y, float width, float height, const Font& f) : text(f) {
        box.setPosition({ x, y }); box.setSize({ width, height });
        box.setFillColor(Color(250, 250, 250)); box.setOutlineColor(Color(200, 200, 200)); box.setOutlineThickness(1.5f);
        text.setCharacterSize(18); text.setFillColor(Color::Black); text.setPosition({ x + 10.f, y + 8.f });
        isSelected = false;
    }
    void handleInput(const sf::Event& event) {
        if (isSelected) {
            if (const auto* te = event.getIf<sf::Event::TextEntered>()) {
                if (te->unicode == '\b' && !inputString.empty()) inputString.pop_back();
                else if (te->unicode < 128 && te->unicode != '\b') inputString += (char)te->unicode;
                text.setString(inputString);
            }
        }
    }
    void updateSelection(Vector2f mp, bool mc) { if (mc) isSelected = box.getGlobalBounds().contains(mp); box.setOutlineColor(isSelected ? Color(190, 20, 40) : Color(200, 200, 200)); }
    void draw(RenderWindow& w) { w.draw(box); w.draw(text); }
    string getText() { return inputString; }
    void clear() { inputString = ""; text.setString(""); }

    void setPosition(Vector2f pos) {
        box.setPosition(pos);
        text.setPosition({ pos.x + 10.f, pos.y + 8.f });
    }
};

class Button {
    RectangleShape rect; Text text;
public:
    Button(float x, float y, float width, float height, string btnText, const Font& f, Color bgColor) : text(f) {
        rect.setPosition({ x, y }); rect.setSize({ width, height }); rect.setFillColor(bgColor);
        text.setString(btnText); text.setCharacterSize(18); text.setFillColor(Color::White);
        FloatRect textRect = text.getLocalBounds();
        text.setOrigin({ textRect.position.x + textRect.size.x / 2.0f, textRect.position.y + textRect.size.y / 2.0f });
        text.setPosition({ x + width / 2.0f, y + height / 2.0f });
    }
    void setPosition(Vector2f pos) {
        rect.setPosition(pos);
        text.setPosition({ pos.x + rect.getSize().x / 2.0f, pos.y + rect.getSize().y / 2.0f });
    }
    void setString(string str) { text.setString(str); }
    bool isClicked(Vector2f mousePos, bool mouseClicked) { return mouseClicked && rect.getGlobalBounds().contains(mousePos); }
    void draw(RenderWindow& window) { window.draw(rect); window.draw(text); }
};

class ActionCard {
    RectangleShape rect; Text text;
public:
    ActionCard(float x, float y, float w, float h, string t, const Font& f, Color c) : text(f) {
        rect.setPosition({ x, y }); rect.setSize({ w, h }); rect.setFillColor(c);
        text.setString(t); text.setCharacterSize(16); text.setFillColor(Color::White);
        FloatRect tr = text.getLocalBounds();
        text.setOrigin({ tr.position.x + tr.size.x / 2.0f, tr.position.y + tr.size.y / 2.0f });
        text.setPosition({ x + w / 2.0f, y + h / 2.0f });
    }
    bool isClicked(Vector2f mp, bool mc) { return mc && rect.getGlobalBounds().contains(mp); }
    void draw(RenderWindow& w, Vector2f mp) {
        if (rect.getGlobalBounds().contains(mp)) rect.setOutlineThickness(3.0f); else rect.setOutlineThickness(0.0f);
        w.draw(rect); w.draw(text);
    }
};

class StatPanel {
    RectangleShape rect;
public:
    StatPanel(float x, float y, float width, float height) {
        rect.setPosition({ x, y }); rect.setSize({ width, height });
        rect.setFillColor(Color::White); rect.setOutlineColor(Color(220, 220, 220)); rect.setOutlineThickness(1);
    }
    void draw(RenderWindow& window) { window.draw(rect); }
};

class SidebarItem {
    RectangleShape rect; Text text; bool isActive;
public:
    SidebarItem(float y, string btnText, const Font& f) : text(f) {
        rect.setPosition({ 0, y }); rect.setSize({ 250.f, 50.f }); rect.setFillColor(Color(25, 30, 36));
        text.setString(btnText); text.setCharacterSize(18); text.setFillColor(Color(200, 200, 200));
        text.setPosition({ 30.f, y + 14.f }); isActive = false;
    }
    bool isClicked(Vector2f mousePos, bool mouseClicked) { return mouseClicked && rect.getGlobalBounds().contains(mousePos); }
    void draw(RenderWindow& window, Vector2f mousePos) {
        if (rect.getGlobalBounds().contains(mousePos) || isActive) {
            rect.setFillColor(Color(190, 20, 40)); text.setFillColor(Color::White);
        }
        else {
            rect.setFillColor(Color(25, 30, 36)); text.setFillColor(Color(200, 200, 200));
        }
        window.draw(rect); window.draw(text);
    }
    void setActive(bool state) { isActive = state; }
};

// --- Main GUI Manager ---
class HospitalGUI {
private:
    RenderWindow window; ScreenState state; Font font;
    HospitalSystem* sys;

    Patient* loggedInPatient; Doctor* loggedInDoctor; Admin* loggedInAdmin;
    string loggedInName, loggedInRole, feedbackMsg;
    int loginRoleType;

    int loginFailCount;
    bool isAccountLocked;

    RectangleShape sidebar, topbar; ActionCard* logoutBtn; StatPanel* mainPanel;
    string viewDataText, actionTitle, inputLabel;
    int currentActionCode;

    TextBox* txtGenericInput; Button* btnSubmitAction, * btnCancelAction, * btnBackFromView;
    TextBox* txtId, * txtPass; Button* btnLogin, * btnGoReg;
    Button* btnLoginPat, * btnLoginDoc, * btnLoginAdm, * btnBackToReg;
    Button* btnMenuPat, * btnMenuDoc, * btnMenuAdm, * btnMenuLogin, * btnMenuExit;

    // Patient
    TextBox* txtRegName, * txtRegAge, * txtRegGen, * txtRegCont, * txtRegPass; Button* btnSubmitPatReg;
    ActionCard* cardBookApp, * cardMyAppts, * cardTopUp, * cardViewBills, * cardPayBill, * cardCancelApp, * cardMedRec;
    TextBox* txtDocId, * txtApptDate, * txtApptTime; Button* btnSubmitBook;

    // Doctor
    TextBox* txtDocRegName, * txtDocRegSpec, * txtDocRegCont, * txtDocRegPass, * txtDocRegFee; Button* btnSubmitDocReg;
    ActionCard* cardDocTodayAppts, * cardDocComplete, * cardDocNoShow, * cardDocPresc, * cardDocHist;
    TextBox* txtPrescAppt, * txtPrescMeds, * txtPrescNotes; Button* btnSubmitPresc;

    // Admin
    TextBox* txtAdmRegName, * txtAdmRegPass; Button* btnSubmitAdmReg;
    ActionCard* cardAddDoc, * cardRemDoc, * cardViewPats, * cardViewDocs, * cardViewAppts, * cardViewBillsAdmin, * cardDischarge, * cardSecLog, * cardDailyRep;

public:
    HospitalGUI(HospitalSystem* s) : sys(s) {
        window.create(sf::VideoMode({ 1100, 750 }), "FAST MENTAL HOSPITAL System");
        state = ScreenState::RegisterMenu; font.openFromFile("arial.ttf");
        loggedInPatient = nullptr; loggedInDoctor = nullptr; loggedInAdmin = nullptr; feedbackMsg = "";
        loginRoleType = 0;
        loginFailCount = 0;
        isAccountLocked = false;

        sidebar.setSize({ 250, 750 }); sidebar.setFillColor(Color(25, 30, 36));
        topbar.setSize({ 850, 70 }); topbar.setPosition({ 250, 0 }); topbar.setFillColor(Color::White);

        mainPanel = new StatPanel(280, 100, 540, 520);

        txtGenericInput = new TextBox(400, 350, 300, 40, font);
        btnSubmitAction = new Button(400, 420, 140, 45, "Confirm", font, Color(40, 167, 69));
        btnCancelAction = new Button(560, 420, 140, 45, "Back", font, Color(190, 20, 40));
        btnBackFromView = new Button(300, 650, 200, 45, "Go Back", font, Color(100, 100, 100));
        logoutBtn = new ActionCard(30, 680, 190, 40, "Logout", font, Color(190, 20, 40));

        // Reg Menu
        btnMenuPat = new Button(400, 180, 300, 50, "1. Patient Registration", font, Color(23, 162, 184));
        btnMenuDoc = new Button(400, 250, 300, 50, "2. Doctor Registration", font, Color(23, 162, 184));
        btnMenuAdm = new Button(400, 320, 300, 50, "3. Admin Registration", font, Color(23, 162, 184));
        btnMenuLogin = new Button(400, 400, 300, 50, "Already have account? Login", font, Color(40, 167, 69));
        btnMenuExit = new Button(400, 470, 300, 50, "Exit Application", font, Color(190, 20, 40));

        // Login Menu Buttons
        btnLoginPat = new Button(400, 200, 300, 50, "1. Login as Patient", font, Color(23, 162, 184));
        btnLoginDoc = new Button(400, 270, 300, 50, "2. Login as Doctor", font, Color(23, 162, 184));
        btnLoginAdm = new Button(400, 340, 300, 50, "3. Login as Admin", font, Color(23, 162, 184));
        btnBackToReg = new Button(400, 430, 300, 50, "Go to Register Menu", font, Color(100, 100, 100));

        // Login Screen
        txtId = new TextBox(400, 250, 300, 40, font); txtPass = new TextBox(400, 320, 300, 40, font);
        btnLogin = new Button(400, 390, 300, 45, "Sign In", font, Color(190, 20, 40));
        btnGoReg = new Button(400, 450, 300, 45, "Go Back", font, Color(100, 100, 100));

        // Patient Setup
        txtRegName = new TextBox(400, 180, 300, 40, font); txtRegAge = new TextBox(400, 250, 140, 40, font);
        txtRegGen = new TextBox(560, 250, 140, 40, font); txtRegCont = new TextBox(400, 320, 300, 40, font);
        txtRegPass = new TextBox(400, 390, 300, 40, font); btnSubmitPatReg = new Button(400, 460, 300, 45, "Register Patient", font, Color(40, 167, 69));

        cardBookApp = new ActionCard(300, 150, 200, 120, "Book Appt", font, Color(190, 20, 40)); cardMyAppts = new ActionCard(530, 150, 200, 120, "My Appts", font, Color(180, 150, 40));
        cardMedRec = new ActionCard(760, 150, 200, 120, "Med Records", font, Color(20, 40, 80)); cardViewBills = new ActionCard(300, 300, 200, 120, "View Bills", font, Color(40, 140, 140));
        cardPayBill = new ActionCard(530, 300, 200, 120, "Pay Bill", font, Color(190, 20, 40)); cardTopUp = new ActionCard(760, 300, 200, 120, "Top Up", font, Color(180, 150, 40));
        cardCancelApp = new ActionCard(300, 450, 200, 120, "Cancel Appt", font, Color(20, 40, 80));
        txtDocId = new TextBox(400, 230, 300, 40, font); txtApptDate = new TextBox(400, 300, 300, 40, font);
        txtApptTime = new TextBox(400, 370, 300, 40, font); btnSubmitBook = new Button(400, 440, 300, 45, "Confirm Booking", font, Color(40, 167, 69));

        // Doctor Setup
        txtDocRegName = new TextBox(400, 160, 300, 40, font); txtDocRegCont = new TextBox(400, 230, 300, 40, font);
        txtDocRegPass = new TextBox(400, 300, 300, 40, font); txtDocRegSpec = new TextBox(400, 370, 140, 40, font);
        txtDocRegFee = new TextBox(560, 370, 140, 40, font); btnSubmitDocReg = new Button(400, 440, 300, 45, "Register Doctor", font, Color(40, 167, 69));

        cardDocTodayAppts = new ActionCard(300, 150, 200, 120, "Today's Appts", font, Color(40, 140, 140)); cardDocComplete = new ActionCard(530, 150, 200, 120, "Mark Complete", font, Color(40, 140, 140));
        cardDocNoShow = new ActionCard(760, 150, 200, 120, "Mark No-Show", font, Color(190, 20, 40)); cardDocPresc = new ActionCard(300, 300, 200, 120, "Write Presc.", font, Color(180, 150, 40));
        cardDocHist = new ActionCard(530, 300, 200, 120, "Patient Hist.", font, Color(20, 40, 80));
        txtPrescAppt = new TextBox(400, 220, 300, 40, font); txtPrescMeds = new TextBox(400, 290, 300, 40, font);
        txtPrescNotes = new TextBox(400, 360, 300, 40, font); btnSubmitPresc = new Button(400, 430, 300, 45, "Save Prescription", font, Color(40, 167, 69));

        // Admin Setup
        txtAdmRegName = new TextBox(400, 220, 300, 40, font); txtAdmRegPass = new TextBox(400, 300, 300, 40, font);
        btnSubmitAdmReg = new Button(400, 380, 300, 45, "Register Admin", font, Color(40, 167, 69));

        cardAddDoc = new ActionCard(300, 150, 200, 120, "Add Doctor", font, Color(40, 167, 69)); cardRemDoc = new ActionCard(530, 150, 200, 120, "Remove Doctor", font, Color(190, 20, 40));
        cardViewPats = new ActionCard(760, 150, 200, 120, "View Patients", font, Color(20, 40, 80)); cardViewDocs = new ActionCard(300, 300, 200, 120, "View Doctors", font, Color(40, 140, 140));
        cardViewAppts = new ActionCard(530, 300, 200, 120, "All Appts", font, Color(180, 150, 40)); cardViewBillsAdmin = new ActionCard(760, 300, 200, 120, "Unpaid Bills", font, Color(190, 20, 40));
        cardDischarge = new ActionCard(300, 450, 200, 120, "Discharge Pat.", font, Color(25, 30, 36)); cardSecLog = new ActionCard(530, 450, 200, 120, "Security Log", font, Color(100, 100, 100));
        cardDailyRep = new ActionCard(760, 450, 200, 120, "Daily Report", font, Color(40, 167, 69));
    }

    void drawMenuPromoBox(RenderWindow& w) {
        RectangleShape promoBox({ 750, 65 });
        promoBox.setPosition({ 175, 15 });
        promoBox.setFillColor(Color(255, 240, 240));
        promoBox.setOutlineColor(Color(190, 20, 40));
        promoBox.setOutlineThickness(2);
        w.draw(promoBox);

        Label promoText(190, 25, "We understand your pain! Knowing how much you are tortured by quizzes, mids, assignments,\nand projects, we offer a special 25% discount exclusively for FAST students!", font, 15, Color(190, 20, 40));
        promoText.draw(w);
    }

    void drawSidebarWidgets(RenderWindow& w) {
        RectangleShape logoBox({ 230, 70 });
        logoBox.setPosition({ 10, 10 });
        logoBox.setFillColor(Color(190, 20, 40));
        logoBox.setOutlineColor(Color::White);
        logoBox.setOutlineThickness(1.0f);
        w.draw(logoBox);
        Label(20, 15, "FAST MENTAL\nHOSPITAL", font, 20, Color::White).draw(w);

        RectangleShape sidePromoBox({ 230, 165 });
        sidePromoBox.setPosition({ 10, 95 });
        sidePromoBox.setFillColor(Color(245, 245, 240));
        sidePromoBox.setOutlineColor(Color(190, 20, 40));
        sidePromoBox.setOutlineThickness(2.0f);
        w.draw(sidePromoBox);

        Label sidePromoText(15, 105, "We understand your\npain! Knowing how\nmuch you are tortured\nby quizzes, mids,\nassignments, and\nprojects, we offer a\nspecial 25% discount\nfor FAST students!", font, 14, Color(190, 20, 40));
        sidePromoText.draw(w);
    }

    void run() {
        while (window.isOpen()) {
            bool mc = false; Vector2f mp = window.mapPixelToCoords(Mouse::getPosition(window));
            while (const std::optional<sf::Event> e = window.pollEvent()) {
                if (e->is<sf::Event::Closed>()) window.close();
                if (const auto* mb = e->getIf<sf::Event::MouseButtonPressed>()) if (mb->button == Mouse::Button::Left) mc = true;

                // Route Keystrokes
                if (state == ScreenState::Login) { txtId->handleInput(*e); txtPass->handleInput(*e); }
                else if (state == ScreenState::RegisterPatient) { txtRegName->handleInput(*e); txtRegAge->handleInput(*e); txtRegGen->handleInput(*e); txtRegCont->handleInput(*e); txtRegPass->handleInput(*e); }
                else if (state == ScreenState::RegisterDoctor) { txtDocRegName->handleInput(*e); txtDocRegSpec->handleInput(*e); txtDocRegCont->handleInput(*e); txtDocRegPass->handleInput(*e); txtDocRegFee->handleInput(*e); }
                else if (state == ScreenState::RegisterAdmin) { txtAdmRegName->handleInput(*e); txtAdmRegPass->handleInput(*e); }
                else if (state == ScreenState::PatientActionScreen || state == ScreenState::DoctorActionScreen || state == ScreenState::AdminActionScreen) { txtGenericInput->handleInput(*e); }
                else if (state == ScreenState::PatientBookAppt) { txtDocId->handleInput(*e); txtApptDate->handleInput(*e); txtApptTime->handleInput(*e); }
                else if (state == ScreenState::DoctorPrescScreen) { txtPrescAppt->handleInput(*e); txtPrescMeds->handleInput(*e); txtPrescNotes->handleInput(*e); }
            }

            // --- CLICK LOGIC ---
            if (state == ScreenState::RegisterMenu) {
                if (btnMenuPat->isClicked(mp, mc)) { state = ScreenState::RegisterPatient; feedbackMsg = ""; }
                if (btnMenuDoc->isClicked(mp, mc)) { state = ScreenState::RegisterDoctor; feedbackMsg = ""; }
                if (btnMenuAdm->isClicked(mp, mc)) { state = ScreenState::RegisterAdmin; feedbackMsg = ""; }
                if (btnMenuLogin->isClicked(mp, mc)) { state = ScreenState::LoginMenu; feedbackMsg = ""; }
                if (btnMenuExit->isClicked(mp, mc)) { window.close(); }
            }
            else if (state == ScreenState::LoginMenu) {
                if (btnLoginPat->isClicked(mp, mc)) { loginRoleType = 1; state = ScreenState::Login; feedbackMsg = ""; txtId->clear(); txtPass->clear(); }
                if (btnLoginDoc->isClicked(mp, mc)) { loginRoleType = 2; state = ScreenState::Login; feedbackMsg = ""; txtId->clear(); txtPass->clear(); }
                if (btnLoginAdm->isClicked(mp, mc)) { loginRoleType = 3; state = ScreenState::Login; feedbackMsg = ""; txtId->clear(); txtPass->clear(); }
                if (btnBackToReg->isClicked(mp, mc)) { state = ScreenState::RegisterMenu; feedbackMsg = ""; }
            }
            else if (state == ScreenState::RegisterPatient) {
                txtRegName->updateSelection(mp, mc); txtRegAge->updateSelection(mp, mc); txtRegGen->updateSelection(mp, mc); txtRegCont->updateSelection(mp, mc); txtRegPass->updateSelection(mp, mc);
                if (btnGoReg->isClicked(mp, mc)) state = ScreenState::RegisterMenu;
                if (btnSubmitPatReg->isClicked(mp, mc)) {
                    try {
                        string n = txtRegName->getText(); int age = stoi(txtRegAge->getText()); char g = txtRegGen->getText()[0]; string c = txtRegCont->getText(); string pass = txtRegPass->getText();
                        if (age > 0 && (g == 'M' || g == 'F' || g == 'm' || g == 'f') && Validator::checkPassword(pass) && Validator::checkContact(c)) {
                            int newId = 0; for (int i = 0; i < sys->getPatients()->getSize(); i++) if (sys->getPatients()->getAll()[i].getId() > newId) newId = sys->getPatients()->getAll()[i].getId();
                            sys->getPatients()->add(Patient(newId + 1, n, pass, age, g, c, 0.0)); FileHandler::syncPatients(sys->getPatients());
                            feedbackMsg = "Patient Admitted! ID: " + to_string(newId + 1); state = ScreenState::LoginMenu;
                        }
                        else feedbackMsg = "Invalid Data / Format!";
                    }
                    catch (...) { feedbackMsg = "Please fill all fields!"; }
                }
            }
            else if (state == ScreenState::RegisterDoctor) {
                txtDocRegName->updateSelection(mp, mc); txtDocRegSpec->updateSelection(mp, mc); txtDocRegCont->updateSelection(mp, mc); txtDocRegPass->updateSelection(mp, mc); txtDocRegFee->updateSelection(mp, mc);
                if (btnGoReg->isClicked(mp, mc)) { if (loggedInAdmin) state = ScreenState::AdminDashboard; else state = ScreenState::RegisterMenu; }
                if (btnSubmitDocReg->isClicked(mp, mc)) {
                    try {
                        string n = txtDocRegName->getText(); string s = txtDocRegSpec->getText(); string c = txtDocRegCont->getText(); string p = txtDocRegPass->getText(); double f = stod(txtDocRegFee->getText());
                        if (Validator::checkPositiveFloat(f) && Validator::checkPassword(p) && Validator::checkContact(c)) {
                            int newId = 0; for (int i = 0; i < sys->getDoctors()->getSize(); i++) if (sys->getDoctors()->getAll()[i].getId() > newId) newId = sys->getDoctors()->getAll()[i].getId();
                            sys->getDoctors()->add(Doctor(newId + 1, n, p, s, c, f)); FileHandler::syncDoctors(sys->getDoctors());
                            feedbackMsg = "Doctor Hired! ID: " + to_string(newId + 1);
                            if (loggedInAdmin) state = ScreenState::AdminDashboard; else state = ScreenState::LoginMenu;
                        }
                        else feedbackMsg = "Invalid Data / Format!";
                    }
                    catch (...) { feedbackMsg = "Please fill all fields!"; }
                }
            }
            else if (state == ScreenState::RegisterAdmin) {
                txtAdmRegName->updateSelection(mp, mc); txtAdmRegPass->updateSelection(mp, mc);
                if (btnGoReg->isClicked(mp, mc)) state = ScreenState::RegisterMenu;
                if (btnSubmitAdmReg->isClicked(mp, mc)) {
                    try {
                        string n = txtAdmRegName->getText(); string p = txtAdmRegPass->getText();
                        if (Validator::checkPassword(p)) {
                            int newId = 0; for (int i = 0; i < sys->getAdmins()->getSize(); i++) if (sys->getAdmins()->getAll()[i].getId() > newId) newId = sys->getAdmins()->getAll()[i].getId();
                            sys->getAdmins()->add(Admin(newId + 1, n, p)); FileHandler::syncAdmins(sys->getAdmins());
                            feedbackMsg = "Admin Appointed! ID: " + to_string(newId + 1); state = ScreenState::LoginMenu;
                        }
                        else feedbackMsg = "Invalid Password!";
                    }
                    catch (...) { feedbackMsg = "Please fill all fields!"; }
                }
            }
            else if (state == ScreenState::Login) {
                txtId->updateSelection(mp, mc); txtPass->updateSelection(mp, mc);
                if (btnGoReg->isClicked(mp, mc)) { state = ScreenState::LoginMenu; feedbackMsg = ""; }
                if (btnLogin->isClicked(mp, mc)) {
                    try {
                        int id = stoi(txtId->getText()); string pass = txtPass->getText(); bool found = false;

                        if (loginRoleType == 1) {
                            for (int i = 0; i < sys->getPatients()->getSize(); i++) {
                                if (sys->getPatients()->getAll()[i].getId() == id && sys->getPatients()->getAll()[i].getPassword() == pass) {
                                    loggedInPatient = &sys->getPatients()->getAll()[i]; loggedInName = loggedInPatient->getName(); loggedInRole = "Patient";
                                    state = ScreenState::PatientDashboard; feedbackMsg = ""; txtId->clear(); txtPass->clear(); found = true; break;
                                }
                            }
                        }
                        else if (loginRoleType == 2) {
                            for (int i = 0; i < sys->getDoctors()->getSize(); i++) {
                                if (sys->getDoctors()->getAll()[i].getId() == id && sys->getDoctors()->getAll()[i].getPassword() == pass) {
                                    loggedInDoctor = &sys->getDoctors()->getAll()[i]; loggedInName = loggedInDoctor->getName(); loggedInRole = "Doctor";
                                    state = ScreenState::DoctorDashboard; feedbackMsg = ""; txtId->clear(); txtPass->clear(); found = true; break;
                                }
                            }
                        }
                        else if (loginRoleType == 3) {
                            for (int i = 0; i < sys->getAdmins()->getSize(); i++) {
                                if (sys->getAdmins()->getAll()[i].getId() == id && sys->getAdmins()->getAll()[i].getPassword() == pass) {
                                    loggedInAdmin = &sys->getAdmins()->getAll()[i]; loggedInName = loggedInAdmin->getName(); loggedInRole = "Admin";
                                    state = ScreenState::AdminDashboard; feedbackMsg = ""; txtId->clear(); txtPass->clear(); found = true; break;
                                }
                            }
                        }

                        // YAHAN NEW SMART LOCKING LOGIC LAGA HAI
                        if (found) {
                            loginFailCount = 0;         // Sahi password pe count 0 ho jaye ga
                            isAccountLocked = false;    // Aur lock toot jaye ga
                        }
                        else {
                            loginFailCount++;
                            string roleStr = (loginRoleType == 1) ? "Patient" : (loginRoleType == 2 ? "Doctor" : "Admin");
                            FileHandler::logSecurity(roleStr, id, "FAILED");

                            if (loginFailCount >= 3) {
                                isAccountLocked = true;
                                feedbackMsg = "Account Locked.Contact Admin";
                                FileHandler::logSecurity(roleStr, id, "LOCKED");
                            }
                            else {
                                feedbackMsg = "Invalid ID/Pass! (" + to_string(3 - loginFailCount) + " tries left)";
                            }
                        }
                    }
                    catch (...) { feedbackMsg = "Valid Numerical ID Required!"; }
                }
            }
            else if (logoutBtn->isClicked(mp, mc)) { state = ScreenState::LoginMenu; loggedInPatient = nullptr; loggedInDoctor = nullptr; loggedInAdmin = nullptr; feedbackMsg = ""; }

            else if (state == ScreenState::PatientDashboard) {
                if (cardTopUp->isClicked(mp, mc)) { actionTitle = "Top Up Balance"; inputLabel = "Enter Amount (PKR):"; currentActionCode = 1; txtGenericInput->clear(); state = ScreenState::PatientActionScreen; feedbackMsg = ""; }
                if (cardPayBill->isClicked(mp, mc)) { actionTitle = "Pay Medical Bill"; inputLabel = "Enter Bill ID:"; currentActionCode = 2; txtGenericInput->clear(); state = ScreenState::PatientActionScreen; feedbackMsg = ""; }
                if (cardCancelApp->isClicked(mp, mc)) { actionTitle = "Cancel Appointment"; inputLabel = "Enter Appt ID:"; currentActionCode = 3; txtGenericInput->clear(); state = ScreenState::PatientActionScreen; feedbackMsg = ""; }
                if (cardBookApp->isClicked(mp, mc)) { txtDocId->clear(); txtApptDate->clear(); txtApptTime->clear(); state = ScreenState::PatientBookAppt; feedbackMsg = "Date: DD-MM-YYYY | Time: 09:00, 10:00"; }

                if (cardMyAppts->isClicked(mp, mc)) {
                    viewDataText = "--- My Appointments ---\n\n"; bool found = false;
                    for (int i = 0; i < sys->getAppointments()->getSize(); i++) { if (sys->getAppointments()->getAll()[i].patId == loggedInPatient->getId()) { viewDataText += "Appt ID: " + to_string(sys->getAppointments()->getAll()[i].id) + " | Doc ID: " + to_string(sys->getAppointments()->getAll()[i].docId) + "\nDate: " + sys->getAppointments()->getAll()[i].date + " | Time: " + sys->getAppointments()->getAll()[i].time + " | Status: " + sys->getAppointments()->getAll()[i].status + "\n\n"; found = true; } }
                    if (!found) viewDataText += "No appointments found.\n"; state = ScreenState::PatientViewData;
                }
                if (cardViewBills->isClicked(mp, mc)) {
                    viewDataText = "--- My Bills ---\n\n"; bool found = false;
                    for (int i = 0; i < sys->getBills()->getSize(); i++) { if (sys->getBills()->getAll()[i].patId == loggedInPatient->getId()) { viewDataText += "Bill ID: " + to_string(sys->getBills()->getAll()[i].id) + " | Amt: PKR " + to_string(sys->getBills()->getAll()[i].amount) + " | Status: " + sys->getBills()->getAll()[i].status + " | Date: " + sys->getBills()->getAll()[i].date + "\n"; found = true; } }
                    if (!found) viewDataText += "No bills found.\n"; state = ScreenState::PatientViewData;
                }
                if (cardMedRec->isClicked(mp, mc)) {
                    viewDataText = "--- Medical Records ---\n\n"; bool found = false;
                    for (int i = 0; i < sys->getPrescriptions()->getSize(); i++) { if (sys->getPrescriptions()->getAll()[i].patId == loggedInPatient->getId()) { viewDataText += "Date: " + sys->getPrescriptions()->getAll()[i].date + " | Doc ID: " + to_string(sys->getPrescriptions()->getAll()[i].docId) + "\nMeds: " + sys->getPrescriptions()->getAll()[i].medicines + "\nNotes: " + sys->getPrescriptions()->getAll()[i].notes + "\n\n"; found = true; } }
                    if (!found) viewDataText += "No records found.\n"; state = ScreenState::PatientViewData;
                }
            }
            else if (state == ScreenState::PatientBookAppt) {
                txtDocId->updateSelection(mp, mc); txtApptDate->updateSelection(mp, mc); txtApptTime->updateSelection(mp, mc);
                if (btnCancelAction->isClicked(mp, mc)) state = ScreenState::PatientDashboard;
                if (btnSubmitBook->isClicked(mp, mc)) {
                    try {
                        int dId = stoi(txtDocId->getText()); string dt = txtApptDate->getText(); string tm = txtApptTime->getText();
                        if (!Validator::checkDate(dt) || !Validator::checkTime(tm)) { feedbackMsg = "Invalid Date or Time Format!"; }
                        else {
                            bool docFound = false; double fee = 0;
                            for (int i = 0; i < sys->getDoctors()->getSize(); i++) { if (sys->getDoctors()->getAll()[i].getId() == dId) { docFound = true; fee = sys->getDoctors()->getAll()[i].getFee(); break; } }
                            if (!docFound) { feedbackMsg = "Doctor ID not found!"; }
                            else {
                                bool conflict = false; int newAppId = 0;
                                for (int i = 0; i < sys->getAppointments()->getSize(); i++) {
                                    if (sys->getAppointments()->getAll()[i].id > newAppId) newAppId = sys->getAppointments()->getAll()[i].id;
                                    if (sys->getAppointments()->getAll()[i].docId == dId && sys->getAppointments()->getAll()[i].date == dt && sys->getAppointments()->getAll()[i].time == tm && sys->getAppointments()->getAll()[i].status != "cancelled") conflict = true;
                                }
                                if (conflict) { feedbackMsg = "Slot already booked!"; }
                                else if (loggedInPatient->getBalance() < fee) { feedbackMsg = "Insufficient Balance (Fee: " + to_string(fee) + ")"; }
                                else {
                                    *loggedInPatient -= fee;
                                    sys->getAppointments()->add(Appointment(newAppId + 1, loggedInPatient->getId(), dId, dt, tm, "pending"));
                                    int newBillId = 0; for (int i = 0; i < sys->getBills()->getSize(); i++) if (sys->getBills()->getAll()[i].id > newBillId) newBillId = sys->getBills()->getAll()[i].id;
                                    sys->getBills()->add(Bill(newBillId + 1, loggedInPatient->getId(), newAppId + 1, fee, "unpaid", dt));
                                    FileHandler::syncPatients(sys->getPatients()); FileHandler::syncAppointments(sys->getAppointments()); FileHandler::syncBills(sys->getBills());
                                    feedbackMsg = "Appointment Booked! ID: " + to_string(newAppId + 1); state = ScreenState::PatientDashboard;
                                }
                            }
                        }
                    }
                    catch (...) { feedbackMsg = "Invalid Data Entered!"; }
                }
            }

            else if (state == ScreenState::DoctorDashboard) {
                if (cardDocComplete->isClicked(mp, mc)) { actionTitle = "Mark Appt Complete"; inputLabel = "Enter Appt ID:"; currentActionCode = 11; txtGenericInput->clear(); state = ScreenState::DoctorActionScreen; feedbackMsg = ""; }
                if (cardDocNoShow->isClicked(mp, mc)) { actionTitle = "Mark Appt No-Show"; inputLabel = "Enter Appt ID:"; currentActionCode = 12; txtGenericInput->clear(); state = ScreenState::DoctorActionScreen; feedbackMsg = ""; }
                if (cardDocHist->isClicked(mp, mc)) { actionTitle = "View Patient History"; inputLabel = "Enter Patient ID:"; currentActionCode = 13; txtGenericInput->clear(); state = ScreenState::DoctorActionScreen; feedbackMsg = ""; }
                if (cardDocPresc->isClicked(mp, mc)) { txtPrescAppt->clear(); txtPrescMeds->clear(); txtPrescNotes->clear(); state = ScreenState::DoctorPrescScreen; feedbackMsg = "Ensure appt is completed first."; }
                if (cardDocTodayAppts->isClicked(mp, mc)) {
                    viewDataText = "--- Today's Appointments ---\n\n"; bool found = false; string today = getTodayDate();
                    for (int i = 0; i < sys->getAppointments()->getSize(); i++) {
                        if (sys->getAppointments()->getAll()[i].docId == loggedInDoctor->getId() && sys->getAppointments()->getAll()[i].date == today) {
                            viewDataText += "Appt ID: " + to_string(sys->getAppointments()->getAll()[i].id) + " | Pat ID: " + to_string(sys->getAppointments()->getAll()[i].patId) + " | Time: " + sys->getAppointments()->getAll()[i].time + " | Status: " + sys->getAppointments()->getAll()[i].status + "\n"; found = true;
                        }
                    }
                    if (!found) viewDataText += "No appointments for today.\n"; state = ScreenState::DoctorViewData;
                }
            }
            else if (state == ScreenState::DoctorPrescScreen) {
                txtPrescAppt->updateSelection(mp, mc); txtPrescMeds->updateSelection(mp, mc); txtPrescNotes->updateSelection(mp, mc);
                if (btnCancelAction->isClicked(mp, mc)) state = ScreenState::DoctorDashboard;
                if (btnSubmitPresc->isClicked(mp, mc)) {
                    try {
                        int aId = stoi(txtPrescAppt->getText()); bool validApp = false; int pId = 0; string today = getTodayDate();
                        for (int i = 0; i < sys->getAppointments()->getSize(); i++) { if (sys->getAppointments()->getAll()[i].id == aId && sys->getAppointments()->getAll()[i].docId == loggedInDoctor->getId() && sys->getAppointments()->getAll()[i].status == "completed") { validApp = true; pId = sys->getAppointments()->getAll()[i].patId; break; } }
                        if (!validApp) { feedbackMsg = "Appt ID invalid or not completed!"; }
                        else {
                            bool exists = false; for (int i = 0; i < sys->getPrescriptions()->getSize(); i++) if (sys->getPrescriptions()->getAll()[i].appId == aId) exists = true;
                            if (exists) { feedbackMsg = "Prescription already exists for this appt!"; }
                            else {
                                int newPrId = 0; for (int i = 0; i < sys->getPrescriptions()->getSize(); i++) if (sys->getPrescriptions()->getAll()[i].id > newPrId) newPrId = sys->getPrescriptions()->getAll()[i].id;
                                sys->getPrescriptions()->add(Prescription(newPrId + 1, aId, pId, loggedInDoctor->getId(), today, txtPrescMeds->getText(), txtPrescNotes->getText()));
                                FileHandler::syncPrescriptions(sys->getPrescriptions()); feedbackMsg = "Prescription Saved!"; state = ScreenState::DoctorDashboard;
                            }
                        }
                    }
                    catch (...) { feedbackMsg = "Invalid Appt ID!"; }
                }
            }

            else if (state == ScreenState::AdminDashboard) {
                if (cardAddDoc->isClicked(mp, mc)) { txtDocRegName->clear(); txtDocRegSpec->clear(); txtDocRegCont->clear(); txtDocRegPass->clear(); txtDocRegFee->clear(); state = ScreenState::RegisterDoctor; feedbackMsg = ""; btnGoReg->setPosition({ 400, 510 }); }
                if (cardRemDoc->isClicked(mp, mc)) { actionTitle = "Remove Doctor"; inputLabel = "Enter Doctor ID:"; currentActionCode = 21; txtGenericInput->clear(); state = ScreenState::AdminActionScreen; feedbackMsg = ""; }
                if (cardDischarge->isClicked(mp, mc)) { actionTitle = "Discharge Patient"; inputLabel = "Enter Patient ID:"; currentActionCode = 22; txtGenericInput->clear(); state = ScreenState::AdminActionScreen; feedbackMsg = ""; }

                if (cardViewPats->isClicked(mp, mc)) {
                    viewDataText = "--- All Patients & Unpaid Bills ---\n\n";
                    for (int i = 0; i < sys->getPatients()->getSize(); i++) {
                        int uc = 0; for (int j = 0; j < sys->getBills()->getSize(); j++) if (sys->getBills()->getAll()[j].patId == sys->getPatients()->getAll()[i].getId() && sys->getBills()->getAll()[j].status == "unpaid") uc++;
                        viewDataText += "ID: " + to_string(sys->getPatients()->getAll()[i].getId()) + " | Name: " + sys->getPatients()->getAll()[i].getName() + " | Unpaid Bills: " + to_string(uc) + "\n";
                    }
                    if (sys->getPatients()->getSize() == 0) viewDataText += "No patients found.\n";
                    state = ScreenState::AdminViewData;
                }
                if (cardViewDocs->isClicked(mp, mc)) {
                    viewDataText = "--- All Doctors ---\n\n";
                    for (int i = 0; i < sys->getDoctors()->getSize(); i++) {
                        viewDataText += "ID: " + to_string(sys->getDoctors()->getAll()[i].getId()) + " | Name: " + sys->getDoctors()->getAll()[i].getName() + " | Spec: " + sys->getDoctors()->getAll()[i].getSpecialty() + " | Fee: PKR " + to_string(sys->getDoctors()->getAll()[i].getFee()) + "\n";
                    }
                    if (sys->getDoctors()->getSize() == 0) viewDataText += "No doctors found.\n";
                    state = ScreenState::AdminViewData;
                }
                if (cardViewAppts->isClicked(mp, mc)) {
                    viewDataText = "--- All Appointments ---\n\n";
                    for (int i = 0; i < sys->getAppointments()->getSize(); i++) {
                        auto a = sys->getAppointments()->getAll()[i];
                        viewDataText += "ID: " + to_string(a.id) + " | Pat: " + to_string(a.patId) + " | Doc: " + to_string(a.docId) + " | Date: " + a.date + " | Status: " + a.status + "\n";
                    }
                    if (sys->getAppointments()->getSize() == 0) viewDataText += "No appointments found.\n";
                    state = ScreenState::AdminViewData;
                }
                if (cardViewBillsAdmin->isClicked(mp, mc)) {
                    viewDataText = "--- Unpaid Bills ---\n\n"; bool found = false;
                    for (int i = 0; i < sys->getBills()->getSize(); i++) {
                        auto b = sys->getBills()->getAll()[i];
                        if (b.status == "unpaid") { viewDataText += "ID: " + to_string(b.id) + " | Pat: " + to_string(b.patId) + " | Amt: PKR " + to_string(b.amount) + " | Date: " + b.date + "\n"; found = true; }
                    }
                    if (!found) viewDataText += "No unpaid bills.\n";
                    state = ScreenState::AdminViewData;
                }
                if (cardSecLog->isClicked(mp, mc)) {
                    viewDataText = "--- Security Logs ---\n\n"; ifstream f("security_log.txt"); string line; int c = 0;
                    while (getline(f, line) && c < 22) { viewDataText += line + "\n"; c++; }
                    if (c == 22) viewDataText += "... (Showing latest logs)\n"; f.close();
                    if (c == 0) viewDataText += "No logs found.\n";
                    state = ScreenState::AdminViewData;
                }
                if (cardDailyRep->isClicked(mp, mc)) {
                    string today = getTodayDate(); int tot = 0, p = 0, c = 0, ns = 0, can = 0; double rev = 0.0;
                    for (int i = 0; i < sys->getAppointments()->getSize(); i++) {
                        if (sys->getAppointments()->getAll()[i].date == today) {
                            tot++; string s = sys->getAppointments()->getAll()[i].status;
                            if (s == "pending") p++; else if (s == "completed") c++; else if (s == "no-show") ns++; else can++;
                        }
                    }
                    for (int i = 0; i < sys->getBills()->getSize(); i++) if (sys->getBills()->getAll()[i].date == today && sys->getBills()->getAll()[i].status == "paid") rev += sys->getBills()->getAll()[i].amount;
                    viewDataText = "--- Daily Report (" + today + ") ---\n\nTotal Appts: " + to_string(tot) + "\nPending: " + to_string(p) + "\nCompleted: " + to_string(c) + "\nNo-Show: " + to_string(ns) + "\nCancelled: " + to_string(can) + "\n\nToday's Revenue: PKR " + to_string(rev) + "\n";
                    state = ScreenState::AdminViewData;
                }
            }

            else if (state == ScreenState::PatientActionScreen || state == ScreenState::DoctorActionScreen || state == ScreenState::AdminActionScreen) {
                txtGenericInput->updateSelection(mp, mc);
                if (btnCancelAction->isClicked(mp, mc)) {
                    if (state == ScreenState::PatientActionScreen) state = ScreenState::PatientDashboard;
                    else if (state == ScreenState::DoctorActionScreen) state = ScreenState::DoctorDashboard;
                    else state = ScreenState::AdminDashboard;
                }
                if (btnSubmitAction->isClicked(mp, mc)) {
                    try {
                        if (currentActionCode == 1) { double amt = stod(txtGenericInput->getText()); if (amt > 0) { *loggedInPatient += amt; FileHandler::syncPatients(sys->getPatients()); feedbackMsg = "Balance Added!"; state = ScreenState::PatientDashboard; } else feedbackMsg = "Amount must be > 0"; }
                        else if (currentActionCode == 2) {
                            int bId = stoi(txtGenericInput->getText()); bool found = false;
                            for (int i = 0; i < sys->getBills()->getSize(); i++) {
                                if (sys->getBills()->getAll()[i].id == bId && sys->getBills()->getAll()[i].patId == loggedInPatient->getId() && sys->getBills()->getAll()[i].status == "unpaid") {
                                    if (loggedInPatient->getBalance() >= sys->getBills()->getAll()[i].amount) { *loggedInPatient -= sys->getBills()->getAll()[i].amount; sys->getBills()->getAll()[i].status = "paid"; FileHandler::syncPatients(sys->getPatients()); FileHandler::syncBills(sys->getBills()); feedbackMsg = "Bill Paid!"; state = ScreenState::PatientDashboard; }
                                    else feedbackMsg = "Insufficient Balance!"; found = true; break;
                                }
                            }
                            if (!found) feedbackMsg = "Invalid Unpaid Bill ID!";
                        }
                        else if (currentActionCode == 3) {
                            int aId = stoi(txtGenericInput->getText()); bool found = false;
                            for (int i = 0; i < sys->getAppointments()->getSize(); i++) {
                                if (sys->getAppointments()->getAll()[i].id == aId && sys->getAppointments()->getAll()[i].patId == loggedInPatient->getId() && sys->getAppointments()->getAll()[i].status == "pending") {
                                    sys->getAppointments()->getAll()[i].status = "cancelled";
                                    double fee = 0; for (int j = 0; j < sys->getDoctors()->getSize(); j++) if (sys->getDoctors()->getAll()[j].getId() == sys->getAppointments()->getAll()[i].docId) fee = sys->getDoctors()->getAll()[j].getFee();
                                    *loggedInPatient += fee;
                                    for (int k = 0; k < sys->getBills()->getSize(); k++) if (sys->getBills()->getAll()[k].appId == aId) sys->getBills()->getAll()[k].status = "cancelled";
                                    FileHandler::syncPatients(sys->getPatients()); FileHandler::syncAppointments(sys->getAppointments()); FileHandler::syncBills(sys->getBills());
                                    feedbackMsg = "Appt Cancelled! Refunded PKR " + to_string(fee); state = ScreenState::PatientDashboard; found = true; break;
                                }
                            }
                            if (!found) feedbackMsg = "Invalid Pending Appt ID!";
                        }
                        else if (currentActionCode == 11 || currentActionCode == 12) {
                            int aId = stoi(txtGenericInput->getText()); bool found = false; string today = getTodayDate();
                            for (int i = 0; i < sys->getAppointments()->getSize(); i++) {
                                if (sys->getAppointments()->getAll()[i].id == aId && sys->getAppointments()->getAll()[i].docId == loggedInDoctor->getId() && sys->getAppointments()->getAll()[i].status == "pending" && sys->getAppointments()->getAll()[i].date == today) {
                                    sys->getAppointments()->getAll()[i].status = (currentActionCode == 11) ? "completed" : "no-show";
                                    if (currentActionCode == 12) { for (int j = 0; j < sys->getBills()->getSize(); j++) if (sys->getBills()->getAll()[j].appId == aId) sys->getBills()->getAll()[j].status = "cancelled"; FileHandler::syncBills(sys->getBills()); }
                                    FileHandler::syncAppointments(sys->getAppointments()); feedbackMsg = "Appt marked as " + sys->getAppointments()->getAll()[i].status; state = ScreenState::DoctorDashboard; found = true; break;
                                }
                            }
                            if (!found) feedbackMsg = "Invalid Pending Appt ID for today!";
                        }
                        else if (currentActionCode == 13) {
                            int pId = stoi(txtGenericInput->getText()); bool allowed = false;
                            for (int i = 0; i < sys->getAppointments()->getSize(); i++) if (sys->getAppointments()->getAll()[i].docId == loggedInDoctor->getId() && sys->getAppointments()->getAll()[i].patId == pId && sys->getAppointments()->getAll()[i].status == "completed") allowed = true;
                            if (!allowed) { feedbackMsg = "Access denied or Patient not found."; }
                            else {
                                viewDataText = "--- Medical History (Pat ID: " + to_string(pId) + ") ---\n\n"; bool f2 = false;
                                for (int i = 0; i < sys->getPrescriptions()->getSize(); i++) { if (sys->getPrescriptions()->getAll()[i].patId == pId && sys->getPrescriptions()->getAll()[i].docId == loggedInDoctor->getId()) { viewDataText += "Date: " + sys->getPrescriptions()->getAll()[i].date + "\nMeds: " + sys->getPrescriptions()->getAll()[i].medicines + "\nNotes: " + sys->getPrescriptions()->getAll()[i].notes + "\n\n"; f2 = true; } }
                                if (!f2) viewDataText += "No history records.\n"; state = ScreenState::DoctorViewData;
                            }
                        }
                        else if (currentActionCode == 21) {
                            int dId = stoi(txtGenericInput->getText()); bool pending = false;
                            for (int i = 0; i < sys->getAppointments()->getSize(); i++) if (sys->getAppointments()->getAll()[i].docId == dId && sys->getAppointments()->getAll()[i].status == "pending") pending = true;
                            if (pending) { feedbackMsg = "Cannot remove: Doctor has pending appts!"; }
                            else {
                                bool found = false;
                                for (int i = 0; i < sys->getDoctors()->getSize(); i++) {
                                    if (sys->getDoctors()->getAll()[i].getId() == dId) { sys->getDoctors()->removeAt(i); FileHandler::syncDoctors(sys->getDoctors()); feedbackMsg = "Doctor Removed Successfully!"; found = true; state = ScreenState::AdminDashboard; break; }
                                }
                                if (!found) feedbackMsg = "Doctor ID not found!";
                            }
                        }
                        else if (currentActionCode == 22) {
                            int pId = stoi(txtGenericInput->getText()); bool block = false;
                            for (int i = 0; i < sys->getBills()->getSize(); i++) if (sys->getBills()->getAll()[i].patId == pId && sys->getBills()->getAll()[i].status == "unpaid") block = true;
                            for (int i = 0; i < sys->getAppointments()->getSize(); i++) if (sys->getAppointments()->getAll()[i].patId == pId && sys->getAppointments()->getAll()[i].status == "pending") block = true;
                            if (block) feedbackMsg = "Cannot discharge: unpaid bills or pending appts!";
                            else {
                                bool found = false;
                                for (int i = 0; i < sys->getPatients()->getSize(); i++) {
                                    if (sys->getPatients()->getAll()[i].getId() == pId) { FileHandler::discharge(sys->getPatients()->getAll()[i], sys->getAppointments(), sys->getPrescriptions(), sys->getBills()); sys->getPatients()->removeAt(i); FileHandler::syncPatients(sys->getPatients()); feedbackMsg = "Patient Discharged & Archived!"; found = true; state = ScreenState::AdminDashboard; break; }
                                }
                                if (!found) feedbackMsg = "Patient ID not found!";
                            }
                        }
                    }
                    catch (...) { feedbackMsg = "Invalid Input format!"; }
                }
            }
            else if (state == ScreenState::PatientViewData || state == ScreenState::DoctorViewData || state == ScreenState::AdminViewData) {
                if (btnBackFromView->isClicked(mp, mc)) {
                    if (state == ScreenState::PatientViewData) state = ScreenState::PatientDashboard;
                    else if (state == ScreenState::DoctorViewData) state = ScreenState::DoctorDashboard;
                    else state = ScreenState::AdminDashboard;
                }
            }

            // --- DRAWING ---
            window.clear(Color(245, 245, 250));
            Label lblFeedback(400, 80, feedbackMsg, font, 18, Color::Red);

            if (state == ScreenState::RegisterMenu) {
                drawMenuPromoBox(window);
                mainPanel->draw(window);
                Label(325, 120, "Welcome to FAST MENTAL HOSPITAL", font, 26, Color(190, 20, 40)).draw(window);
                btnMenuPat->draw(window); btnMenuDoc->draw(window); btnMenuAdm->draw(window); btnMenuLogin->draw(window);
                btnMenuExit->draw(window);
                lblFeedback.draw(window);
            }
            else if (state == ScreenState::LoginMenu) {
                drawMenuPromoBox(window);
                mainPanel->draw(window);
                Label(420, 120, "Select Login Role", font, 26, Color(190, 20, 40)).draw(window);
                btnLoginPat->draw(window); btnLoginDoc->draw(window); btnLoginAdm->draw(window); btnBackToReg->draw(window);
                lblFeedback.draw(window);
            }
            else if (state == ScreenState::Login) {
                mainPanel->draw(window);
                string loginTitleStr = (loginRoleType == 1) ? "Patient Login" : (loginRoleType == 2 ? "Doctor Login" : "Admin Login");
                Label(440, 160, loginTitleStr, font, 26, Color(190, 20, 40)).draw(window);
                Label(400, 220, "User ID:", font, 16).draw(window); txtId->draw(window); Label(400, 290, "Password:", font, 16).draw(window); txtPass->draw(window);
                btnLogin->setPosition({ 400, 380 }); btnLogin->draw(window); btnGoReg->setPosition({ 400, 450 }); btnGoReg->draw(window); lblFeedback.draw(window);
            }
            else if (state == ScreenState::RegisterPatient) {
                mainPanel->draw(window); Label(400, 120, "Patient Reg", font, 24, Color(190, 20, 40)).draw(window);
                Label(400, 150, "Name", font, 14).draw(window); txtRegName->setPosition({ 400, 170 }); txtRegName->draw(window);
                Label(400, 220, "Age", font, 14).draw(window); txtRegAge->setPosition({ 400, 240 }); txtRegAge->draw(window);
                Label(560, 220, "Gender M/F", font, 14).draw(window); txtRegGen->setPosition({ 560, 240 }); txtRegGen->draw(window);
                Label(400, 290, "Contact", font, 14).draw(window); txtRegCont->setPosition({ 400, 310 }); txtRegCont->draw(window);
                Label(400, 360, "Password", font, 14).draw(window); txtRegPass->setPosition({ 400, 380 }); txtRegPass->draw(window);
                btnSubmitPatReg->setPosition({ 400, 450 }); btnSubmitPatReg->draw(window);
                btnGoReg->setPosition({ 400, 510 }); btnGoReg->draw(window); lblFeedback.draw(window);
            }
            else if (state == ScreenState::RegisterDoctor) {
                mainPanel->draw(window); Label(400, 120, "Doctor Reg", font, 24, Color(190, 20, 40)).draw(window);
                Label(400, 150, "Name", font, 14).draw(window); txtDocRegName->setPosition({ 400, 170 }); txtDocRegName->draw(window);
                Label(400, 220, "Contact", font, 14).draw(window); txtDocRegCont->setPosition({ 400, 240 }); txtDocRegCont->draw(window);
                Label(400, 290, "Password", font, 14).draw(window); txtDocRegPass->setPosition({ 400, 310 }); txtDocRegPass->draw(window);
                Label(400, 360, "Spec", font, 14).draw(window); txtDocRegSpec->setPosition({ 400, 380 }); txtDocRegSpec->draw(window);
                Label(560, 360, "Fee", font, 14).draw(window); txtDocRegFee->setPosition({ 560, 380 }); txtDocRegFee->draw(window);
                btnSubmitDocReg->setPosition({ 400, 450 }); btnSubmitDocReg->draw(window);
                btnGoReg->setPosition({ 400, 510 }); btnGoReg->draw(window); lblFeedback.draw(window);
            }
            else if (state == ScreenState::RegisterAdmin) {
                mainPanel->draw(window); Label(400, 120, "Admin Reg", font, 24, Color(190, 20, 40)).draw(window);
                Label(400, 170, "Name", font, 14).draw(window); txtAdmRegName->setPosition({ 400, 190 }); txtAdmRegName->draw(window);
                Label(400, 260, "Password", font, 14).draw(window); txtAdmRegPass->setPosition({ 400, 280 }); txtAdmRegPass->draw(window);
                btnSubmitAdmReg->setPosition({ 400, 370 }); btnSubmitAdmReg->draw(window);
                btnGoReg->setPosition({ 400, 440 }); btnGoReg->draw(window); lblFeedback.draw(window);
            }
            else {
                window.draw(sidebar); window.draw(topbar); logoutBtn->draw(window, mp);
                drawSidebarWidgets(window);
                Label(280, 20, loggedInRole + " Dashboard", font, 22, Color::Black).draw(window);
                Label(850, 20, "Welcome, " + loggedInName, font, 18, Color(150, 150, 150)).draw(window);

                if (loggedInPatient) { Label(600, 25, "Balance: PKR " + to_string(loggedInPatient->getBalance()), font, 18, Color(40, 167, 69)).draw(window); }
                lblFeedback.setPosition({ 280, 80 }); lblFeedback.draw(window);

                if (state == ScreenState::PatientDashboard) {
                    cardBookApp->draw(window, mp); cardMyAppts->draw(window, mp); cardMedRec->draw(window, mp); cardViewBills->draw(window, mp); cardPayBill->draw(window, mp); cardTopUp->draw(window, mp); cardCancelApp->draw(window, mp);
                }
                else if (state == ScreenState::DoctorDashboard) {
                    cardDocTodayAppts->draw(window, mp); cardDocComplete->draw(window, mp); cardDocNoShow->draw(window, mp); cardDocPresc->draw(window, mp); cardDocHist->draw(window, mp);
                }
                else if (state == ScreenState::AdminDashboard) {
                    cardAddDoc->draw(window, mp); cardRemDoc->draw(window, mp); cardViewPats->draw(window, mp); cardViewDocs->draw(window, mp); cardViewAppts->draw(window, mp); cardViewBillsAdmin->draw(window, mp); cardDischarge->draw(window, mp); cardSecLog->draw(window, mp); cardDailyRep->draw(window, mp);
                }
                else if (state == ScreenState::PatientActionScreen || state == ScreenState::DoctorActionScreen || state == ScreenState::AdminActionScreen) {
                    mainPanel->draw(window); Label(400, 200, actionTitle, font, 24, Color(190, 20, 40)).draw(window); Label(400, 270, inputLabel, font, 18).draw(window);
                    txtGenericInput->setPosition({ 400, 300 }); txtGenericInput->draw(window); btnSubmitAction->setPosition({ 400, 370 }); btnSubmitAction->draw(window); btnCancelAction->setPosition({ 560, 370 }); btnCancelAction->draw(window);
                }
                else if (state == ScreenState::PatientBookAppt) {
                    mainPanel->draw(window); Label(400, 130, "Book Doctor Appt", font, 24, Color(190, 20, 40)).draw(window); Label(400, 180, "Doctor ID:", font, 14).draw(window); txtDocId->setPosition({ 400, 200 }); txtDocId->draw(window); Label(400, 260, "Date (DD-MM-YYYY):", font, 14).draw(window); txtApptDate->setPosition({ 400, 280 }); txtApptDate->draw(window); Label(400, 340, "Time (09:00, 10:00...):", font, 14).draw(window); txtApptTime->setPosition({ 400, 360 }); txtApptTime->draw(window); btnSubmitBook->setPosition({ 400, 430 }); btnSubmitBook->draw(window); btnCancelAction->setPosition({ 400, 490 }); btnCancelAction->draw(window);
                }
                else if (state == ScreenState::DoctorPrescScreen) {
                    mainPanel->draw(window); Label(400, 130, "Write Prescription", font, 24, Color(190, 20, 40)).draw(window); Label(400, 180, "Appt ID:", font, 14).draw(window); txtPrescAppt->setPosition({ 400, 200 }); txtPrescAppt->draw(window); Label(400, 260, "Medicines:", font, 14).draw(window); txtPrescMeds->setPosition({ 400, 280 }); txtPrescMeds->draw(window); Label(400, 340, "Notes:", font, 14).draw(window); txtPrescNotes->setPosition({ 400, 360 }); txtPrescNotes->draw(window); btnSubmitPresc->setPosition({ 400, 430 }); btnSubmitPresc->draw(window); btnCancelAction->setPosition({ 400, 490 }); btnCancelAction->draw(window);
                }
                else if (state == ScreenState::PatientViewData || state == ScreenState::DoctorViewData || state == ScreenState::AdminViewData) {
                    StatPanel viewPanel(280, 120, 780, 500); viewPanel.draw(window); Label(300, 140, viewDataText, font, 16, Color(50, 50, 50)).draw(window); btnBackFromView->draw(window);
                }
            }
            window.display();
        }
    }
};