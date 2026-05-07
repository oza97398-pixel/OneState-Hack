// ===================================================================
// One State RP - Ultimate Hack Script v12.0 (C++ | .dylib)
// الميزات: نقاط (0‑10M) ، مال ، مهام الميناء ، تخفي ، حماية
// الأوامر في شات اللعبة:
//   Omas@1010  - تفعيل جميع الهاكات
//   /gang N    - إضافة N نقطة (0-10,000,000)
//   /money N   - إضافة N مال
//   /claim     - صرف مكافأة مهمة الميناء
//   /port      - تشغيل/إيقاف الجمع التلقائي للنقاط
//   /status    - عرض الإحصائيات
// ===================================================================

#include <iostream>
#include <thread>
#include <chrono>
#include <random>
#include <string>
#include <algorithm>
#include <map>
#include <cstdlib>
#include <ctime>

using namespace std;

// -------------------- إعدادات السكربت --------------------
bool STEALTH_MODE = true;                 // وضع التخفي (لا رسائل ملحوظة)
bool ANTI_BAN = true;                     // تأخير عشوائي بين الأوامر
bool AUTO_PORT_MISSION_ACTIVE = false;    // تشغيل/إيقاف التجميع التلقائي

int GANG_POINTS = 0;                      // نقاط العصابات
int MONEY = 0;                            // المال
int PORT_MISSION_COUNT = 0;               // عدد مهام الميناء المنفذة

// -------------------- نظام الحماية (Anti‑Ban) --------------------
class AntiBan {
private:
    mt19937 rng;
    uniform_int_distribution<int> dist;
    map<string, int> counter;
public:
    AntiBan() : rng(chrono::steady_clock::now().time_since_epoch().count()),
                dist(5, 20) {}
    
    void wait() {
        if (!ANTI_BAN) return;
        int delay = dist(rng);
        if (!STEALTH_MODE) 
            cout << "[🛡️] تأخير " << delay << " ثانية (حماية)" << endl;
        this_thread::sleep_for(chrono::seconds(delay));
    }
    
    bool isFrequent(const string& action) {
        counter[action]++;
        if (counter[action] > 6) {
            wait();
            counter[action] = 0;
            return true;
        }
        return false;
    }
};

AntiBan antiBan;

// -------------------- الدوال الأساسية --------------------
void addGangPoints(int amount) {
    if (amount < 0) amount = 0;
    if (amount > 10000000) amount = 10000000;
    
    antiBan.wait();
    if (antiBan.isFrequent("gang")) return;
    
    GANG_POINTS += amount;
    if (!STEALTH_MODE) {
        cout << "[💰] +" << amount << " نقطة | الإجمالي: " << GANG_POINTS << endl;
    }
}

void addMoney(int amount) {
    if (amount < 0) amount = 0;
    if (amount > 10000000) amount = 10000000;
    
    antiBan.wait();
    if (antiBan.isFrequent("money")) return;
    
    MONEY += amount;
    if (!STEALTH_MODE) {
        cout << "[💵] +" << amount << " مال | الإجمالي: " << MONEY << endl;
    }
}

void ClaimPortReward() {
    antiBan.wait();
    if (antiBan.isFrequent("claim")) return;
    
    int reward = 5000 + (rand() % 15000);   // عشوائي بين 5000 و 20000
    GANG_POINTS += reward;
    PORT_MISSION_COUNT++;
    
    if (!STEALTH_MODE) {
        cout << "[⚓] مهمة الميناء #" << PORT_MISSION_COUNT 
             << " | +" << reward << " نقطة" << endl;
    }
}

// -------------------- معالجة أوامر الدردشة --------------------
void processCommand(const string& msg) {
    string cmd = msg;
    transform(cmd.begin(), cmd.end(), cmd.begin(), ::tolower);
    
    if (cmd == "omas@1010") {
        addGangPoints(1000000);
        addMoney(1000000);
        AUTO_PORT_MISSION_ACTIVE = true;
        if (!STEALTH_MODE)
            cout << "✅ تم تفعيل جميع الهاكات" << endl;
    }
    else if (cmd.substr(0, 6) == "/gang ") {
        try {
            int points = stoi(cmd.substr(6));
            addGangPoints(points);
        } catch (...) {
            if (!STEALTH_MODE)
                cout << "❗ خطأ: الرقم غير صالح" << endl;
        }
    }
    else if (cmd.substr(0, 7) == "/money ") {
        try {
            int money = stoi(cmd.substr(7));
            addMoney(money);
        } catch (...) {
            if (!STEALTH_MODE)
                cout << "❗ خطأ: الرقم غير صالح" << endl;
        }
    }
    else if (cmd == "/claim") {
        ClaimPortReward();
    }
    else if (cmd == "/port") {
        AUTO_PORT_MISSION_ACTIVE = !AUTO_PORT_MISSION_ACTIVE;
        if (!STEALTH_MODE) {
            cout << (AUTO_PORT_MISSION_ACTIVE ? 
                "[⚓] التجميع التلقائي: مفعل" : 
                "[⚓] التجميع التلقائي: معطل") << endl;
        }
    }
    else if (cmd == "/status") {
        cout << "\n═══════════════════════════════════════" << endl;
        cout << "📊 نقاط العصابات : " << GANG_POINTS << endl;
        cout << "💰 المال         : " << MONEY << endl;
        cout << "⚓ مهام الميناء  : " << PORT_MISSION_COUNT << endl;
        cout << "🕵️ وضع التخفي   : " << (STEALTH_MODE ? "مفعل" : "معطل") << endl;
        cout << "🔄 Auto Port     : " << (AUTO_PORT_MISSION_ACTIVE ? "مفعل" : "معطل") << endl;
        cout << "═══════════════════════════════════════" << endl;
    }
}

// -------------------- الحلقة التلقائية (Auto Port Mission) --------------------
void autoPortMissionLoop() {
    while (true) {
        if (AUTO_PORT_MISSION_ACTIVE) {
            ClaimPortReward();
            // انتظار عشوائي بين 60 و 120 ثانية
            this_thread::sleep_for(chrono::seconds(60 + (rand() % 60)));
        } else {
            this_thread::sleep_for(chrono::seconds(5));
        }
    }
}

// -------------------- عرض المعلومات الأولية --------------------
void showBanner() {
    cout << "\n╔══════════════════════════════════════════════════════════╗" << endl;
    cout << "║          🔥  ONE STATE RP – ULTIMATE HACK v12.0  🔥       ║" << endl;
    cout << "╠══════════════════════════════════════════════════════════╣" << endl;
    cout << "║  ✅ تم الحقن بنجاح                                       ║" << endl;
    cout << "║  🕵️ وضع التخفي: مفعل                                     ║" << endl;
    cout << "║  📝 الأوامر المتاحة:                                     ║" << endl;
    cout << "║      Omas@1010  – تفعيل جميع الهاكات                     ║" << endl;
    cout << "║      /gang N    – إضافة N نقطة (0–10 مليون)              ║" << endl;
    cout << "║      /money N   – إضافة N من المال                       ║" << endl;
    cout << "║      /claim     – صرف مكافأة مهمة الميناء                ║" << endl;
    cout << "║      /port      – تشغيل/إيقاف التجميع التلقائي           ║" << endl;
    cout << "║      /status    – عرض الإحصائيات                         ║" << endl;
    cout << "╚══════════════════════════════════════════════════════════╝" << endl;
}

// -------------------- نقطة الدخول (تُنفذ عند تحميل المكتبة) --------------------
__attribute__((constructor))
void onLoad() {
    srand(static_cast<unsigned>(time(nullptr)));   // لضمان عشوائية حقيقية
    showBanner();
    
    // بدء خيط المهام التلقائية
    thread portThread(autoPortMissionLoop);
    portThread.detach();
    
    cout << "\n💡 اكتب 'Omas@1010' في شات اللعبة لبدء الهاكات." << endl;
}