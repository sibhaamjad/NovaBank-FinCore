// Sibha Amjad | Wajeeha Nasir | Section: FT 3A
// FinCore GUI screen (Dear ImGui). The GUI only talks to the Bank; all business rules stay in the Bank/Account classes.
#include <iostream>
#include <sstream>
#include <string>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <cfloat>
#include "imgui.h"
#include "FinCoreGui.h"
#include "Bank.h"
using namespace std;

ImFont* g_uiFont = nullptr;
ImFont* g_monoFont = nullptr;

// Catches everything the Bank prints with cout so the GUI can show it in the output panel.
class CoutCapture {
private:
    ostringstream oss;
    streambuf* old;

public:
    CoutCapture() { old = cout.rdbuf(oss.rdbuf()); }
    ~CoutCapture() { cout.rdbuf(old); }
    string text() const { return oss.str(); }
};

// The GUI only talks to the Bank; customers are created here and outlive it.
Customer ayesha("C101", "Ayesha Khan", "03001234567");
Customer bilal("C102", "Bilal Traders", "03111234567");
Bank bank;

bool setupDone = false;
bool demoLoaded = false;
Customer* myCustomers[10];
int myCustomerCount = 0;
char newName[32] = "";
char newPhone[32] = "";
int newType = 0;
char newOpening[24] = "";
char newPin[24] = "";
char newTerm[24] = "";
bool loggedIn = false;
string currentId = "";
string logText = "Welcome to NovaBank FinCore.\nLoad the demo accounts or open an account to get started.";
string shownText = "";

char loginId[32] = "";
char loginPin[24] = "";
char amount[24] = "";
char actionPin[24] = "";
char lastN[24] = "";
char toId[32] = "";
char payFrom[32] = "";
char payTo[32] = "";
char payDesc[32] = "";
char payAmount[24] = "";
char cancelId[24] = "";
char loanAmount[24] = "";
char loanRate[24] = "";
char loanTerm[24] = "";
char loanNo[24] = "";

// Colour palette (dark navy background, teal accent).
const ImVec4 TEAL(0.10f, 0.72f, 0.68f, 1.0f);
const ImVec4 GREEN(0.20f, 0.74f, 0.42f, 1.0f);
const ImVec4 RED(0.93f, 0.33f, 0.36f, 1.0f);
const ImVec4 BLUE(0.25f, 0.52f, 0.95f, 1.0f);
const ImVec4 ORANGE(0.95f, 0.62f, 0.18f, 1.0f);
const ImVec4 PURPLE(0.58f, 0.42f, 0.93f, 1.0f);
const ImVec4 GREY(0.60f, 0.66f, 0.78f, 1.0f);
const ImVec4 TEXTC(0.93f, 0.95f, 0.98f, 1.0f);
const ImVec4 CARD(0.09f, 0.12f, 0.21f, 1.0f);
const ImVec4 OUTBG(0.04f, 0.06f, 0.11f, 1.0f);

// A number box that starts empty and only accepts digits and a dot.
bool NumField(const char* label, char* buf, int size) {
    return ImGui::InputTextWithHint(label, "type here", buf, size, ImGuiInputTextFlags_CharsDecimal);
}

Money toMoney(double x) {
    Money m;
    m.setFromDouble(x);
    return m;
}

// Creates the sample customers and the three accounts from the handout.
void loadDemo() {
    bank.registerCustomer(&ayesha);
    bank.registerCustomer(&bilal);
    bank.openAccount("Savings", &ayesha, Money(100000, 0), 1234, 0);
    bank.openAccount("Current", &bilal, Money(250000, 0), 4321, 0);
    bank.openAccount("FixedDeposit", &ayesha, Money(200000, 0), 5555, 12);
}

// Rounded corners, navy theme, teal accents and roomy spacing, set once.
void setupStyle() {
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding = 0.0f;
    s.ChildRounding = 16.0f;
    s.FrameRounding = 10.0f;
    s.TabRounding = 10.0f;
    s.GrabRounding = 10.0f;
    s.PopupRounding = 10.0f;
    s.ScrollbarRounding = 10.0f;
    s.ScrollbarSize = 12.0f;
    s.WindowPadding = ImVec2(28, 22);
    s.FramePadding = ImVec2(12, 8);
    s.ItemSpacing = ImVec2(12, 12);
    s.ChildBorderSize = 1.0f;
    s.TabBarBorderSize = 0.0f;
    s.SeparatorTextBorderSize = 2.0f;
    s.SeparatorTextPadding = ImVec2(10, 6);

    ImVec4* c = s.Colors;
    c[ImGuiCol_WindowBg] = ImVec4(0.06f, 0.08f, 0.14f, 1.0f);
    c[ImGuiCol_ChildBg] = CARD;
    c[ImGuiCol_Border] = ImVec4(0.16f, 0.21f, 0.34f, 1.0f);
    c[ImGuiCol_Text] = TEXTC;
    c[ImGuiCol_FrameBg] = ImVec4(0.12f, 0.16f, 0.27f, 1.0f);
    c[ImGuiCol_FrameBgHovered] = ImVec4(0.17f, 0.22f, 0.36f, 1.0f);
    c[ImGuiCol_FrameBgActive] = ImVec4(0.20f, 0.26f, 0.42f, 1.0f);
    c[ImGuiCol_Button] = TEAL;
    c[ImGuiCol_ButtonHovered] = ImVec4(0.16f, 0.80f, 0.76f, 1.0f);
    c[ImGuiCol_ButtonActive] = ImVec4(0.07f, 0.55f, 0.52f, 1.0f);
    c[ImGuiCol_Tab] = ImVec4(0.12f, 0.16f, 0.27f, 1.0f);
    c[ImGuiCol_TabHovered] = ImVec4(0.16f, 0.62f, 0.60f, 1.0f);
    c[ImGuiCol_TabSelected] = ImVec4(0.10f, 0.55f, 0.52f, 1.0f);
    c[ImGuiCol_Separator] = ImVec4(0.20f, 0.26f, 0.40f, 1.0f);
    c[ImGuiCol_ScrollbarBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
    c[ImGuiCol_ScrollbarGrab] = ImVec4(0.25f, 0.31f, 0.47f, 1.0f);
    c[ImGuiCol_PlotLines] = TEAL;
    c[ImGuiCol_PlotLinesHovered] = ORANGE;
}

// A big rounded button in the colour you choose.
bool ColorButton(const char* label, ImVec4 color) {
    ImVec4 hover(color.x + 0.08f, color.y + 0.08f, color.z + 0.08f, 1.0f);
    ImVec4 press(color.x * 0.8f, color.y * 0.8f, color.z * 0.8f, 1.0f);
    ImGui::PushStyleColor(ImGuiCol_Button, color);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, hover);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, press);
    bool clicked = ImGui::Button(label, ImVec2(ImGui::CalcTextSize(label).x + 36, ImGui::GetFontSize() * 2.0f));
    ImGui::PopStyleColor(3);
    return clicked;
}

// Small grey capital-style caption used on the cards.
void Caption(const char* text) {
    ImGui::PushFont(g_uiFont, 15.0f);
    ImGui::TextColored(GREY, "%s", text);
    ImGui::PopFont();
}

// Red for problems, green for good news, grey for separators, white otherwise.
ImVec4 lineColor(const string& l) {
    const char* bad[] = {"ejected", "Wrong", "not found", "FAILED", "failed", "Could not", "not allowed", "Cannot", "nsufficient"};
    for (int i = 0; i < 9; i++)
        if (l.find(bad[i]) != string::npos) return RED;
    const char* good[] = {"approved", "passed", "Deposited", "Withdrawn", "created", "successful", "cancelled", "Installment paid", "Month-end done", "scheduled"};
    for (int i = 0; i < 10; i++)
        if (l.find(good[i]) != string::npos) return GREEN;
    if (l.rfind("---", 0) == 0 || l.rfind("===", 0) == 0) return GREY;
    return TEXTC;
}

// Shown at the top of tabs that need a logged-in account.
void needLoginMessage() {
    ImGui::TextColored(ORANGE, "Please login first (Login tab).");
}

// Title, subtitle and the logged-in chip on the right.
void drawHeader() {
    ImGui::PushFont(g_uiFont, 38.0f);
    ImGui::TextColored(TEAL, "NovaBank FinCore");
    ImGui::PopFont();

    string chip = loggedIn ? ("Logged in: " + currentId) : string("Not logged in");
    ImVec4 chipColor = loggedIn ? GREEN : ORANGE;
    float chipW = ImGui::CalcTextSize(chip.c_str()).x + 26.0f;
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetWindowWidth() - ImGui::GetStyle().WindowPadding.x - chipW);
    ImGui::AlignTextToFramePadding();
    ImVec2 p = ImGui::GetCursorScreenPos();
    ImGui::GetWindowDrawList()->AddCircleFilled(ImVec2(p.x + 7.0f, p.y + ImGui::GetFontSize() * 0.9f), 6.0f, ImGui::ColorConvertFloat4ToU32(chipColor));
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 22.0f);
    ImGui::TextColored(chipColor, "%s", chip.c_str());

    ImGui::TextColored(GREY, "Digital banking, payments and lending");
}

// Two cards: current balance on the left, month-end balance history chart on the right.
void drawCards() {
    float fs = ImGui::GetFontSize();
    float total = ImGui::GetContentRegionAvail().x;
    float gap = ImGui::GetStyle().ItemSpacing.x;
    float leftW = total * 0.40f - gap * 0.5f;
    float rightW = total - leftW - gap;
    float cardH = fs * 7.8f;
    Account* a = loggedIn ? bank.findAccount(currentId) : nullptr;

    ImGui::BeginChild("balanceCard", ImVec2(leftW, cardH), ImGuiChildFlags_Borders, ImGuiWindowFlags_NoScrollbar);
    Caption("AVAILABLE BALANCE");
    if (a != nullptr) {
        CoutCapture cap;
        a->getBalance().display();
        ImGui::PushFont(g_uiFont, 36.0f);
        ImGui::TextColored(GREEN, "%s", cap.text().c_str());
        ImGui::PopFont();
        ImGui::TextColored(GREY, "%s  |  %s", a->getID().c_str(), a->getAccountType().c_str());
    } else {
        ImGui::PushFont(g_uiFont, 36.0f);
        ImGui::TextColored(GREY, "Rs. --");
        ImGui::PopFont();
        ImGui::TextColored(GREY, "Login to see your balance");
    }
    ImGui::EndChild();

    ImGui::SameLine();

    ImGui::BeginChild("chartCard", ImVec2(rightW, cardH), ImGuiChildFlags_Borders, ImGuiWindowFlags_NoScrollbar);
    Caption("MONTH-END BALANCE HISTORY");
    int n = (a != nullptr) ? a->getMonthsRecorded() : 0;
    if (n > 12) n = 12;
    if (a == nullptr) {
        ImGui::TextColored(GREY, "Login to see the balance chart.");
    } else if (n < 2) {
        ImGui::TextColored(GREY, "Run month-end at least twice to draw the chart.");
    } else {
        float hist[12];
        for (int i = 0; i < n; i++) hist[i] = (float)a->getMonthEndBalance(i).toDouble();
        CoutCapture cap;
        a->getMonthEndBalance(n - 1).display();
        string summary = to_string(n) + " months  |  latest " + cap.text();
        ImGui::SameLine();
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - ImGui::CalcTextSize(summary.c_str()).x);
        ImGui::TextColored(TEAL, "%s", summary.c_str());
        ImVec2 sz(ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y);
        ImGui::PlotLines("##history", hist, n, 0, nullptr, FLT_MAX, FLT_MAX, sz);
    }
    ImGui::EndChild();
}

// The tab bar with every action (left panel).
void drawTabs() {
    ImGui::PushItemWidth(250);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(9, 6));
    bool tabsOpen = ImGui::BeginTabBar("tabs", ImGuiTabBarFlags_FittingPolicyScroll);
    ImGui::PopStyleVar();
    if (tabsOpen) {

        if (ImGui::BeginTabItem("Open")) {
            ImGui::SeparatorText("Create a new account");
            ImGui::InputTextWithHint("Customer name", "full name", newName, sizeof(newName));
            ImGui::InputTextWithHint("Phone", "03XXXXXXXXX", newPhone, sizeof(newPhone));
            ImGui::Combo("Account type", &newType, "Savings\0Current\0FixedDeposit\0");
            NumField("Opening balance (Rs.)", newOpening, sizeof(newOpening));
            NumField("Set PIN", newPin, sizeof(newPin));
            if (newType == 2) NumField("FD term (months)", newTerm, sizeof(newTerm));
            if (ColorButton("Create account", GREEN)) {
                if (newName[0] == 0 || myCustomerCount >= 10) {
                    logText = "Could not create account: customer name is required";
                } else {
                    Customer* c = new Customer("C" + to_string(200 + myCustomerCount), newName, newPhone);
                    myCustomers[myCustomerCount++] = c;
                    bank.registerCustomer(c);
                    const char* types[] = {"Savings", "Current", "FixedDeposit"};
                    string id = bank.openAccount(types[newType], c, toMoney(atof(newOpening)), atoi(newPin), atoi(newTerm));
                    if (id == "") logText = "Could not create account";
                    else logText = "Account created! ID: " + id;
                }
            }
            ImGui::SameLine();
            if (!demoLoaded && ColorButton("Load demo accounts", ORANGE)) {
                loadDemo();
                demoLoaded = true;
                logText = "Demo accounts created:\nS-1001 (PIN 1234)\nCU-2001 (PIN 4321)\nFD-3001 (PIN 5555)";
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Login")) {
            ImGui::SeparatorText("Sign in to an account");
            ImGui::InputTextWithHint("Account ID", "e.g. S-1001", loginId, sizeof(loginId));
            NumField("PIN", loginPin, sizeof(loginPin));
            if (ColorButton("Login", GREEN)) {
                if (bank.findAccount(loginId) == nullptr) {
                    logText = "Account not found";
                } else if (bank.verifyAccountPin(loginId, atoi(loginPin))) {
                    loggedIn = true;
                    currentId = loginId;
                    logText = "Login successful";
                } else {
                    logText = "Wrong PIN or account locked";
                }
            }
            ImGui::SameLine();
            if (ColorButton("Logout", RED)) {
                loggedIn = false;
                currentId = "";
                logText = "Logged out";
            }
            ImGui::Spacing();
            if (!demoLoaded) {
                ImGui::TextColored(GREY, "No accounts yet? Load the sample accounts:");
                if (ColorButton("Load demo accounts", ORANGE)) {
                    loadDemo();
                    demoLoaded = true;
                    logText = "Demo accounts created:\nS-1001 (PIN 1234)\nCU-2001 (PIN 4321)\nFD-3001 (PIN 5555)";
                }
            } else {
                ImGui::TextColored(GREY, "Demo logins: S-1001 / 1234,  CU-2001 / 4321,  FD-3001 / 5555");
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Cash")) {
            if (!loggedIn) {
                needLoginMessage();
            } else {
                ImGui::SeparatorText("Move money in or out");
                NumField("Amount (Rs.)", amount, sizeof(amount));
                NumField("PIN (for withdraw)", actionPin, sizeof(actionPin));
                if (ColorButton("Deposit", GREEN)) {
                    if (bank.deposit(currentId, toMoney(atof(amount))))
                        logText = "Deposited";
                    else
                        logText = "Deposit rejected";
                }
                ImGui::SameLine();
                if (ColorButton("Withdraw", RED)) {
                    if (!bank.verifyAccountPin(currentId, atoi(actionPin)))
                        logText = "Wrong PIN or account locked";
                    else if (bank.withdraw(currentId, toMoney(atof(amount))))
                        logText = "Withdrawn";
                    else
                        logText = "Withdrawal rejected";
                }
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Statement")) {
            Account* a = loggedIn ? bank.findAccount(currentId) : nullptr;
            if (a == nullptr) {
                needLoginMessage();
            } else {
                ImGui::SeparatorText("Transaction history");
                NumField("How many entries", lastN, sizeof(lastN));
                if (ColorButton("Full statement", BLUE)) {
                    CoutCapture cap;
                    a->getHistory().displayStatement();
                    logText = cap.text();
                }
                ImGui::SameLine();
                if (ColorButton("Show last N", PURPLE)) {
                    CoutCapture cap;
                    a->getHistory().displayRecent(atoi(lastN));
                    logText = cap.text();
                }
                if (ColorButton("Link check", ORANGE)) {
                    if (a->getHistory().validateLinks())
                        logText = "Link check passed";
                    else
                        logText = "Link check FAILED";
                }
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Transfer")) {
            if (!loggedIn) {
                needLoginMessage();
            } else {
                ImGui::SeparatorText("Send money to another account");
                ImGui::InputTextWithHint("To account", "account ID", toId, sizeof(toId));
                NumField("Amount (Rs.)", amount, sizeof(amount));
                NumField("PIN", actionPin, sizeof(actionPin));
                if (ColorButton("Transfer", BLUE)) {
                    CoutCapture cap;
                    bank.transfer(currentId, toId, toMoney(atof(amount)), atoi(actionPin));
                    logText = cap.text();
                }
                ImGui::SameLine();
                if (ColorButton("Undo last transfer", ORANGE)) {
                    CoutCapture cap;
                    bank.undoLastTransfer(currentId, atoi(actionPin));
                    logText = cap.text();
                }
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Schedule")) {
            ImGui::SeparatorText("Add a scheduled payment");
            ImGui::InputTextWithHint("From", "account ID", payFrom, sizeof(payFrom));
            ImGui::InputTextWithHint("To", "account ID", payTo, sizeof(payTo));
            NumField("Payment amount (Rs.)", payAmount, sizeof(payAmount));
            ImGui::InputTextWithHint("Description", "e.g. rent", payDesc, sizeof(payDesc));
            if (ColorButton("Add payment", GREEN)) {
                int id = bank.schedulePayment(payFrom, payTo, toMoney(atof(payAmount)), payDesc);
                logText = "Payment scheduled, request ID " + to_string(id);
            }
            ImGui::SeparatorText("Manage the schedule");
            NumField("Request ID", cancelId, sizeof(cancelId));
            if (ColorButton("Cancel payment", RED)) {
                if (bank.cancelPayment(atoi(cancelId)))
                    logText = "Payment cancelled";
                else
                    logText = "Payment not found";
            }
            ImGui::SameLine();
            if (ColorButton("Show schedule", BLUE)) {
                CoutCapture cap;
                bank.showSchedule();
                logText = cap.text();
            }
            if (ColorButton("Process Day", PURPLE)) {
                CoutCapture cap;
                bank.processEndOfDay();
                logText = cap.text();
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Loan")) {
            if (!loggedIn) {
                needLoginMessage();
            } else {
                ImGui::SeparatorText("Apply for a loan");
                NumField("Loan amount (Rs.)", loanAmount, sizeof(loanAmount));
                NumField("Yearly rate (%)", loanRate, sizeof(loanRate));
                NumField("Term (months)", loanTerm, sizeof(loanTerm));
                if (ColorButton("Apply for loan", GREEN)) {
                    CoutCapture cap;
                    bank.applyForLoan(currentId, toMoney(atof(loanAmount)), atof(loanRate), atoi(loanTerm));
                    logText = cap.text();
                }
                ImGui::SeparatorText("Repayment");
                NumField("Loan number", loanNo, sizeof(loanNo));
                if (ColorButton("Pay next installment", BLUE)) {
                    if (bank.payNextInstallment(atoi(loanNo)))
                        logText = "Installment paid";
                    else
                        logText = "Could not pay installment";
                }
                ImGui::SameLine();
                if (ColorButton("Show loan schedule", PURPLE)) {
                    CoutCapture cap;
                    bank.showLoanSchedule(atoi(loanNo));
                    logText = cap.text();
                }
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Month-end")) {
            ImGui::SeparatorText("Bank reports");
            if (ColorButton("Run month-end", ORANGE)) {
                CoutCapture cap;
                bank.runMonthEnd();
                logText = "Month-end done\n" + cap.text();
            }
            ImGui::SameLine();
            if (ColorButton("Bank summary", BLUE)) {
                CoutCapture cap;
                bank.printBankSummary();
                logText = cap.text();
            }
            if (loggedIn) {
                if (ColorButton("Balance statistics", PURPLE)) {
                    CoutCapture cap;
                    bank.balanceStatistics(currentId);
                    logText = cap.text();
                }
            }
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }
    ImGui::PopItemWidth();
}

// The output panel (right side): prints logText line by line in a fixed-width font.
void drawOutput() {
    Caption("OUTPUT");
    ImGui::SameLine();
    float clearW = ImGui::CalcTextSize("Clear").x + ImGui::GetStyle().FramePadding.x * 2;
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - clearW);
    if (ImGui::SmallButton("Clear")) logText = "";
    ImGui::Separator();

    ImGui::PushStyleColor(ImGuiCol_ChildBg, OUTBG);
    ImGui::BeginChild("outputText", ImVec2(0, 0), ImGuiChildFlags_Borders, ImGuiWindowFlags_HorizontalScrollbar);
    if (shownText != logText) {
        shownText = logText;
        ImGui::SetScrollY(0.0f);
    }
    ImGui::PushFont(g_monoFont, 18.0f);
    istringstream in(logText);
    string line;
    while (getline(in, line)) {
        ImGui::PushStyleColor(ImGuiCol_Text, lineColor(line));
        ImGui::TextUnformatted(line.c_str());
        ImGui::PopStyleColor();
    }
    ImGui::PopFont();
    ImGui::EndChild();
    ImGui::PopStyleColor();
}

void DrawFinCoreUI() {
    if (!setupDone) {
        setupStyle();
        setupDone = true;
    }

    const ImGuiViewport* vp = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(vp->WorkPos);
    ImGui::SetNextWindowSize(vp->WorkSize);
    ImGui::Begin("NovaBank FinCore", nullptr,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
                 ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoScrollbar);
    ImGui::PushFont(g_uiFont, 20.0f);

    drawHeader();
    ImGui::Spacing();
    drawCards();

    float total = ImGui::GetContentRegionAvail().x;
    float gap = ImGui::GetStyle().ItemSpacing.x;
    float leftW = total * 0.56f - gap * 0.5f;

    ImGui::BeginChild("formsPanel", ImVec2(leftW, 0), ImGuiChildFlags_Borders);
    drawTabs();
    ImGui::EndChild();

    ImGui::SameLine();

    ImGui::BeginChild("outputPanel", ImVec2(0, 0), ImGuiChildFlags_Borders);
    drawOutput();
    ImGui::EndChild();

    ImGui::PopFont();
    ImGui::End();
}
