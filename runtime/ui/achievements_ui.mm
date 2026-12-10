// The Progress and Achievements tabs (F1 menu; the start screen's Settings) and the popup when one is earned, in the pause screens'
// style (theme.h) - runtime/achievements.h. The popup's pictures and its timing started from kryptalivian's pull
// request #100.
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <chrono>
#include <string>

#include "imgui.h"
#include "option_rows.h"
#include "theme.h"

#include "../achievements.h"
#include "../completion.h"
#include "../retroach.h"
extern "C" {
#include "../settings.h"
}

// ------------------------------------------------------------------ the pictures
// A small line drawing for each kind (r: its radius)
static void badge(ImDrawList *dl, int kind, ImVec2 c, float r, ImU32 ink) {
    auto P = [&](float x, float y) { return ImVec2(c.x + x * r, c.y + y * r); };
    float t = fmaxf(1.0f, r * 0.13f);
    auto L = [&](float x0, float y0, float x1, float y1) { dl->AddLine(P(x0, y0), P(x1, y1), ink, t); };
    switch (kind) {
    case ACH_BADGE_BOSS:  // a skull-ish mask
        dl->AddCircle(P(0, -0.1f), r * 0.72f, ink, 24, t);
        dl->AddCircleFilled(P(-0.28f, -0.15f), r * 0.16f, ink), dl->AddCircleFilled(P(0.28f, -0.15f), r * 0.16f, ink);
        L(-0.3f, 0.62f, -0.3f, 0.9f), L(0, 0.62f, 0, 0.9f), L(0.3f, 0.62f, 0.3f, 0.9f);
        break;
    case ACH_BADGE_BEAM:  // a shot with its trail
        dl->AddCircle(P(0.35f, -0.35f), r * 0.32f, ink, 16, t);
        L(-0.85f, 0.85f, 0.12f, -0.12f), L(-0.85f, 0.45f, -0.25f, -0.15f), L(-0.45f, 0.85f, 0.15f, 0.25f);
        break;
    case ACH_BADGE_GEAR:  // the Morph Ball
        dl->AddCircle(c, r * 0.8f, ink, 24, t);
        L(-0.8f, 0, 0.8f, 0), L(0, -0.8f, 0, 0.8f);
        break;
    case ACH_BADGE_SUIT:  // a helmet's visor
        dl->AddCircle(P(0, 0.05f), r * 0.8f, ink, 24, t);
        dl->AddRect(P(-0.55f, -0.25f), P(0.55f, 0.25f), ink, r * 0.2f, 0, t);
        break;
    case ACH_BADGE_MISSILE:
        dl->AddTriangle(P(0.85f, -0.85f), P(0.15f, -0.45f), P(0.45f, -0.15f), ink, t);
        L(0.3f, -0.3f, -0.6f, 0.6f), L(-0.6f, 0.6f, -0.85f, 0.35f), L(-0.6f, 0.6f, -0.35f, 0.85f);
        break;
    case ACH_BADGE_BOMB:
        dl->AddCircle(P(-0.1f, 0.15f), r * 0.62f, ink, 20, t);
        L(0.3f, -0.3f, 0.6f, -0.65f), L(0.6f, -0.65f, 0.85f, -0.6f);
        break;
    case ACH_BADGE_ARTIFACT: {  // a Chozo Artifact's diamond
        ImVec2 q[4] = {P(0, -0.9f), P(0.62f, 0), P(0, 0.9f), P(-0.62f, 0)};
        dl->AddPolyline(q, 4, ink, ImDrawFlags_Closed, t);
        L(-0.62f, 0, 0.62f, 0);
        break;
    }
    case ACH_BADGE_ESCAPE:  // Samus's gunship from above
        dl->AddTriangle(P(0, -0.85f), P(0.75f, 0.6f), P(-0.75f, 0.6f), ink, t);
        L(0, -0.3f, 0, 0.6f);
        break;
    case ACH_BADGE_MAP: {  // a folded map
        ImVec2 q[6] = {P(-0.85f, -0.6f), P(-0.3f, -0.8f), P(0.3f, -0.6f), P(0.85f, -0.8f), P(0.85f, 0.6f), P(-0.85f, 0.8f)};
        dl->AddPolyline(q, 6, ink, ImDrawFlags_Closed, t);
        L(-0.3f, -0.8f, -0.3f, 0.65f), L(0.3f, -0.6f, 0.3f, 0.7f);
        break;
    }
    case ACH_BADGE_SCAN:  // the Scan Visor's brackets around a dot
        L(-0.85f, -0.4f, -0.85f, -0.85f), L(-0.85f, -0.85f, -0.4f, -0.85f), L(0.85f, -0.4f, 0.85f, -0.85f),
            L(0.85f, -0.85f, 0.4f, -0.85f), L(-0.85f, 0.4f, -0.85f, 0.85f), L(-0.85f, 0.85f, -0.4f, 0.85f),
            L(0.85f, 0.4f, 0.85f, 0.85f), L(0.85f, 0.85f, 0.4f, 0.85f);
        dl->AddCircleFilled(c, r * 0.22f, ink);
        break;
    case ACH_BADGE_TIME:
        dl->AddCircle(c, r * 0.82f, ink, 24, t);
        L(0, 0, 0, -0.55f), L(0, 0, 0.42f, 0.22f);
        break;
    }
}

// ------------------------------------------------------------------ the tab
static std::string when_text(int64_t t) {
    time_t tt = (time_t)t;
    struct tm tmv;
#ifdef _WIN32
    localtime_s(&tmv, &tt);
#else
    localtime_r(&tt, &tmv);
#endif
    char buf[64];
    strftime(buf, sizeof buf, "%B %d, %Y", &tmv);
    return buf;
}

// ------------------------------------------------------------------ RetroAchievements (runtime/retroach.c)
// "Log in with your phone"'s QR code, under its description, and how it's going (runtime/ra_phone.c). Black on white
// with the 4 modules of white around it readers need, each module whole pixels (sharp edges).
static float phone_code_draw(ImDrawList *dl, ImVec2 at, float w, float h, void *) {
    RaPhone ph;
    ra_phone_status(&ph);
    ImFont *font = ImGui::GetFont();
    float fs = ImGui::GetFontSize();
    char line[400];  // (under the code: a login turned down, the time left)
    if (ph.state == RA_PHONE_LOGGING_IN) snprintf(line, sizeof line, "Logging in...");
    else if (ph.state == RA_PHONE_WAITING && ph.size)
        snprintf(line, sizeof line, "%s%sWaiting for your phone: %d:%02d left.", ph.msg, ph.msg[0] ? "\n\n" : "",
                 ph.secs_left / 60, ph.secs_left % 60);
    else if (ph.state == RA_PHONE_WAITING) snprintf(line, sizeof line, "Making the code...");
    else return 0;
    // ... and, smaller, what to do if the page won't open
    std::string hint;
    if (ph.state == RA_PHONE_WAITING && ph.size) {
        hint = "Your phone needs to be on this computer's network: its Wi-Fi, not mobile data. A VPN on this computer "
               "or a guest Wi-Fi can keep it out.";
        if (ph.where_count > 1)
            hint += std::string(" The page won't open? Press again for this computer's next address (this is ") +
                    ph.where + ", " + std::to_string(ph.where_n) + " of " + std::to_string(ph.where_count) + ").";
        else if (ph.where[0])
            hint += std::string(" The code is for this computer's address ") + ph.where + ".";
    }
    float hs = fs * 0.8f, th = font->CalcTextSizeA(fs, FLT_MAX, w, line).y, y = at.y,
          hh = hint.empty() ? 0 : font->CalcTextSizeA(hs, FLT_MAX, w, hint.c_str()).y + fs * 0.5f;
    if (ph.size && ph.state == RA_PHONE_WAITING) {
        int total = ph.size + 8, m = (int)floorf(fminf(fminf(w, h - th - hh - fs), fs * 16) / total);
        if (m < 2) m = 2;
        float x0 = floorf(at.x), y0 = floorf(at.y), side = (float)(m * total);
        dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x0 + side, y0 + side), IM_COL32_WHITE);
        for (int yy = 0; yy < ph.size; yy++)
            for (int xx = 0; xx < ph.size;) {  // (a row's runs of dark modules, a rectangle each)
                if (!ra_phone_dark(&ph, xx, yy)) { xx++; continue; }
                int x1 = xx;
                while (x1 < ph.size && ra_phone_dark(&ph, x1, yy)) x1++;
                dl->AddRectFilled(ImVec2(x0 + (float)((4 + xx) * m), y0 + (float)((4 + yy) * m)),
                                  ImVec2(x0 + (float)((4 + x1) * m), y0 + (float)((5 + yy) * m)), IM_COL32_BLACK);
                xx = x1;
            }
        y = y0 + side + fs * 0.5f;
    }
    dl->AddText(font, fs, ImVec2(at.x, y), theme::u32(theme::mp_bright), line, NULL, w);
    y += th;
    if (!hint.empty()) {
        dl->AddText(font, hs, ImVec2(at.x, y + fs * 0.5f), theme::u32(theme::mp_text_dim), hint.c_str(), NULL, w);
        y += hh;
    }
    return y + fs * 0.4f - at.y;
}

// The account the achievements earned here go to: logged out, its name and password (sent once, for a token); logged
// in, what's on the account and Log out.
static void retroachievements_rows(void) {
    static char user[64], pass[256];
    opt_section("RetroAchievements");
    RaStatus st;
    ra_status(&st);
    RaPhone ph;
    ra_phone_status(&ph);
    static unsigned phone_done;
    if (ph.done != phone_done) {  // (logged in from the phone: achievements on, as the Log in button does)
        phone_done = ph.done;
        g_settings.achievements = true;
        settings_save();
    }
    if (st.logged_in && ph.state == RA_PHONE_WAITING) ra_phone_stop();  // (logged in here meanwhile)
    std::string about =
        "Sends the achievements you earn here to your RetroAchievements account (retroachievements.org), to its Metroid "
        "Prime set for the GameCube, which these follow. They count there in Casual mode, as RetroAchievements allows "
        "for ports like this one; achievements you earned here before logging in go too.\n\nOnly a login token is "
        "kept, in retroachievements.txt next to the save folder - not your password.";
    if (st.state == RA_UNAVAILABLE) {
        opt_disable_next();
        opt_action("Account", "", (about + "\n\n" + st.msg).c_str());
        return;
    }
    if (!st.logged_in) {
        std::string d = about + "\n\nNo account yet? Make one at retroachievements.org.";
        if (!user[0] && st.user[0] && !opt_text_editing("Username")) snprintf(user, sizeof user, "%s", st.user);
        if (opt_text("Username", user, sizeof user, "Not filled in", d.c_str())) {}
        bool enter = opt_password("Password", pass, sizeof pass, "Not filled in", d.c_str());
        bool busy = st.state == RA_WORKING, ready = user[0] && pass[0] && !busy;
        if (!ready) opt_disable_next();
        if ((opt_button(busy ? "Logging in..." : "Log in", (about + "\n\nLogging in turns achievements on.").c_str()) ||
             enter) && ready) {
            g_settings.achievements = true;
            settings_save();
            ra_login(user, pass);
            memset(pass, 0, sizeof pass);
        }
        // ... or from a phone: a QR code opens a login page the game serves on this network (runtime/ra_phone.c)
        const char *pv = "";
        std::string pd;
        if (ph.state == RA_PHONE_WAITING || ph.state == RA_PHONE_LOGGING_IN) {
            pv = ph.state == RA_PHONE_LOGGING_IN ? "Logging in..." : "Code shown";
            pd = "Scan this code with your phone's camera, then log in on the page it opens.";  // (more under the code)
        } else {
            pd = "Type your name and password on your phone instead, with its own keyboard and saved passwords: press "
                 "to show a code, scan it with your phone's camera, and a login page opens there. Your phone needs to be "
                 "on the same network as this computer (the same Wi-Fi or router).\n\nThe game itself serves that page, "
                 "on your network only, while the code is shown (5 minutes at most). Your password comes to the game "
                 "scrambled with a key only the code holds, and goes from here to RetroAchievements as when you type it "
                 "here.";
#ifdef _WIN32
            pd += "\n\nThe first time, Windows may ask whether PrimeRecomp may use your network: allow it, or your phone "
                  "can't reach the page.";
#endif
            if (ph.state == RA_PHONE_FAILED && ph.msg[0]) pd = std::string(ph.msg) + "\n\n" + pd;
        }
        if (busy && ph.state != RA_PHONE_LOGGING_IN) opt_disable_next();
        if (opt_action("Log in with your phone", pv, pd.c_str()) && !busy) ra_phone_start();
        opt_desc_picture(phone_code_draw, NULL);
        if (st.msg[0] && !busy) {
            opt_disable_next();
            opt_action(st.state == RA_REFUSED ? "Logged out" : "Not logged in", "", st.msg);
        }
        return;
    }
    std::string d = about;
    if (st.msg[0]) d += std::string("\n\n") + st.msg;
    opt_action("Account", st.user, d.c_str());
    if (st.points) {
        char v[32];
        snprintf(v, sizeof v, "%u", st.points);
        opt_action("Casual points", v, "Your account's points in Casual mode, as RetroAchievements counts them.");
    }
    if (st.counted) {
        char v[48];
        snprintf(v, sizeof v, "%d", st.on_account);
        std::string od = "Achievements earned here that your account has.";
        if (st.waiting) od += "\n\n" + std::to_string(st.waiting) + " more still to send: " +
                              (st.state == RA_OFFLINE ? "they go once RetroAchievements can be reached." : "on their way.");
        if (st.unplaced) od += "\n\n" + std::to_string(st.unplaced) + " earned here have no matching achievement in the "
                               "set, so they aren't sent.";
        opt_action("On your account", v, od.c_str());
    } else {
        opt_disable_next();
        opt_action("On your account", "", st.state == RA_OFFLINE ? st.msg : "Shown once you're playing: the game tells "
                   "RetroAchievements you're playing it and sends what's yours.");
    }
    if (!g_settings.achievements) {
        opt_disable_next();
        opt_action("Achievements are off", "", "Turn on Achievements above: while they're off nothing is earned, so "
                   "nothing is sent.");
    }
    if (opt_button("Log out", "Forget the login on this computer: retroachievements.txt is deleted. Achievements earned "
                   "here stay, and go to the next account you log in with."))
        ra_logout();
}

static void achievements_rows(void) {
    opt_section("Achievements");
    int n = ach_count(), earned = 0;
    for (int i = 0; i < n; i++) earned += ach_earned(i) != 0;
    char sum[48];
    snprintf(sum, sizeof sum, "%d of %d", earned, n);
    std::string intro =
        "Metroid Prime's milestones, earned as they happen in play: its bosses, upgrades, maps and rooms, the Log Book's "
        "scans, Hard mode, and a few challenges. They follow RetroAchievements' Metroid Prime set for the GameCube.\n\n"
        "What a save already holds when you load it doesn't count: from there on, each one is earned as it happens. "
        "Cheats don't stop them.\n\nThey're kept in achievements.txt, next to the save folder, apart from your saves.";
    {
        RaStatus rs;
        ra_status(&rs);
        if (rs.logged_in)
            intro += "\n\nWhile you're logged in to RetroAchievements (below), the list and the popups show the set's "
                     "own names and descriptions.";
    }
    if (ach_file_error()) intro += "\n\nachievements.txt couldn't be read or written: new ones are shown but may not be kept.";
    if (opt_toggle("Achievements", &g_settings.achievements, false,
                   "Earn achievements as you play, each with a popup at the bottom of the screen as it's earned.\n\n"
                   "Off: none are earned and nothing pops up over the game. The ones already earned stay in the list.\n\n"
                   "Turned on in the middle of a game, they count from that moment on, as when a save is loaded."))
        settings_save();
    if (!g_settings.achievements) opt_disable_next();
    if (opt_toggle("Popups", &g_settings.ach_popups, true,
                   "A popup at the bottom of the screen as each achievement is earned.\n\nOff: they're still earned "
                   "(and sent to RetroAchievements when you're logged in below), without a popup over the game - for "
                   "your own notifications instead."))
        settings_save();
    opt_action("Earned", sum, intro.c_str());
    retroachievements_rows();
    opt_section("All achievements");
    static int filter = 0;
    static const char *const shows[] = {"All", "Earned", "Not yet"};
    opt_choice("Show", &filter, shows, 3, 0, "Which achievements the list shows: all of them, the ones you've earned, "
               "or the ones still to earn.", true);
    int shown = 0;
    for (int g = 0; g < ACH_GROUPS; g++) {
        bool any = false;
        for (int i = 0; i < n; i++) {
            const AchInfo *a = ach_info(i);
            int64_t when = ach_earned(i);
            if (a->group != g || (filter == 1 && !when) || (filter == 2 && when)) continue;
            if (!any) opt_section(ach_group_name(g)), any = true;
            shown++;
            int have = 0, need = 0;
            bool pct = false, counted = ach_progress(i, &have, &need, &pct);
            char value[32] = "";
            // (logged in to RetroAchievements: the set's own name and description - the whole name on top, as a long
            // one is cut short in the row)
            char ra_title[128], ra_desc[256];
            bool ra = ra_names(a->id, ra_title, sizeof ra_title, ra_desc, sizeof ra_desc);
            std::string desc = ra ? std::string(ra_title) + "\n\n" + ra_desc : std::string(a->desc);
            if (when) {
                desc += "\n\nEarned " + when_text(when) + ".";
            } else {
                desc += "\n\nNot earned yet.";
                if (counted) {
                    if (pct) snprintf(value, sizeof value, "%d%%", have);
                    else snprintf(value, sizeof value, "%d / %d", have, need);
                    char so[64];
                    if (pct) snprintf(so, sizeof so, " So far: %d%%.", have);
                    else snprintf(so, sizeof so, " So far: %d of %d.", have, need);
                    desc += so;
                }
            }
            opt_check(ra ? ra_title : a->title, when != 0, value, desc.c_str());
        }
    }
    if (!shown) {
        opt_disable_next();
        opt_action(filter == 1 ? "None earned yet" : "All earned", "", filter == 1 ? "Play on: each one shows up here "
                   "as it's earned." : "Every achievement is earned.");
    }
}

// ------------------------------------------------------------------ the Progress tab's completion rows (runtime/completion.h)
// The latest play's counts, as Metroid Fusion shows them after its ending: the items by kind (as the game's Item
// percentage counts them: 99 pickups), the Log Book's scans, each area's rooms explored. "Hide the counts" (a setting)
// for players who'd rather not see what's left.
static void completion_rows(void) {
    opt_section("Completion");
    if (opt_toggle("Hide the counts", &g_settings.completion_hidden, false,
                   "Hides how much of the game you've found, for when you'd rather not see what's left.\n\nOff: the "
                   "items, scans and rooms explored of your latest play show below."))
        settings_save();
    Completion c;
    bool known = completion_get(&c);
    if (g_settings.completion_hidden || !known) {
        opt_disable_next();
        opt_action(g_settings.completion_hidden ? "Counts hidden" : "Nothing played yet", "",
                   g_settings.completion_hidden ? "Turn off \"Hide the counts\" above to see them."
                                                : "Play: what you find shows up here, from your latest play.");
        return;
    }
    char v[48], d[900];
    std::string from = "From your latest play";
    static const char *const diffs[] = {"Casual", "Normal", "Hard"};
    if (c.difficulty >= 0 && c.difficulty < 3) from += std::string(", on ") + diffs[c.difficulty];
    if (c.play_time > 0) {
        int t = (int)c.play_time;
        snprintf(v, sizeof v, ", play time %d:%02d", t / 3600, t / 60 % 60);
        from += v;
    }
    from += c.when ? " (" + when_text(c.when) + ")." : ".";
    from += " Read from the game as you play (the latest moment, saved or not) and kept in completion.txt, next to the "
            "save folder. On the Frigate Orpheon the items don't count yet: Samus loses them there.";

    opt_section("Items");
    snprintf(v, sizeof v, "%d%%", c.items_pct);
    snprintf(d, sizeof d, "The game's own item percentage, as its Inventory shows it: the Missile Launcher, 49 Missile "
             "Expansions, 14 Energy Tanks, the Power Bomb and 4 Power Bomb Expansions, 18 more upgrades and the 12 "
             "Chozo Artifacts.\n\n%s", from.c_str());
    opt_action("Item collection", v, d);
    int mp = c.missiles / 5, pbp = c.power_bombs > 3 ? c.power_bombs - 3 : c.power_bombs;
    snprintf(v, sizeof v, "%d / 250", c.missiles);
    snprintf(d, sizeof d, "Missile capacity: 5 from the Missile Launcher and 5 more from each of the 49 Missile "
             "Expansions. Found: %d of their 50.", mp);
    opt_action("Missiles", v, d);
    snprintf(v, sizeof v, "%d / 14", c.energy_tanks);
    opt_action("Energy Tanks", v, "Each Energy Tank adds 100 energy.");
    snprintf(v, sizeof v, "%d / 8", c.power_bombs);
    snprintf(d, sizeof d, "Power Bomb capacity: 4 from the Power Bomb and 1 more from each of the 4 Power Bomb "
             "Expansions. Found: %d of their 5.", pbp);
    opt_action("Power Bombs", v, d);
    {
        int n = completion_upgrade_count(), have = 0;
        std::string got, left;
        for (int i = 0; i < n; i++) {
            bool h = (c.upgrades >> i) & 1;
            have += h;
            (h ? got : left) += std::string((h ? got : left).empty() ? "" : ", ") + completion_upgrade_name(i);
        }
        snprintf(v, sizeof v, "%d / %d", have, n);
        std::string ud = "The beams, the Charge Beam's combos, the Morph Ball's upgrades, the boots, the Grapple Beam, "
                         "the suits and the visors (the Missile Launcher and the Power Bomb are counted above).";
        if (!got.empty()) ud += "\n\nFound: " + got + ".";
        if (!left.empty()) ud += "\n\nStill to find: " + left + ".";
        opt_action("Upgrades", v, ud.c_str());
    }
    {
        int have = 0;
        std::string got;
        for (int i = 0; i < 12; i++)
            if ((c.artifacts >> i) & 1) have++, got += std::string(got.empty() ? "" : ", ") + completion_artifact_name(i);
        snprintf(v, sizeof v, "%d / 12", have);
        std::string ad = "The twelve Chozo Artifacts the Artifact Temple asks for.";
        if (!got.empty()) ad += "\n\nFound: the Artifacts of " + got + ".";
        opt_action("Chozo Artifacts", v, ad.c_str());
    }

    opt_section("Log Book");
    if (c.scans_total) {
        snprintf(v, sizeof v, "%d / %d", c.scans_done, c.scans_total);
        snprintf(d, sizeof d, "The scans the Log Book counts toward the game's scan percentage: %d%%.",
                 c.scans_done * 100 / c.scans_total);
        opt_action("Scans", v, d);
    } else {
        opt_disable_next();
        opt_action("Scans", "-", "Not read yet: play on a moment.");
    }

    opt_section("Rooms explored");
    for (int a = 0; a < COMPLETION_AREAS; a++) {
        if (!c.rooms_total[a]) continue;
        snprintf(v, sizeof v, "%d / %d", c.rooms_visited[a], c.rooms_total[a]);
        snprintf(d, sizeof d, "Rooms of %s you've been in, of %d.%s", completion_area_name(a), c.rooms_total[a],
                 c.mapped[a] ? " Its map station: used." : "");
        opt_check(completion_area_name(a), c.rooms_visited[a] >= c.rooms_total[a], v, d);
    }
}

// The Progress tab: the latest play's completion. (The achievements shared it from 2026-11-29, for fewer tabs, until
// the user asked for their own again, 2026-12-09.)
void progress_tab(float scale) {
    opt_begin("##progress", scale);
    completion_rows();
    opt_end();
}

// The Achievements tab: on or off, their popups, RetroAchievements, and the list
void achievements_tab(float scale) {
    opt_begin("##achievements", scale);
    achievements_rows();
    opt_end();
}

// ------------------------------------------------------------------ the popup
static int g_pop = -1;     // the one shown (-1: none)
static double g_pop_t0;    // since when
static const double kPopSeconds = 6.0;

static double seconds(void) {
    using namespace std::chrono;
    return duration<double>(steady_clock::now().time_since_epoch()).count();
}

// Is one showing (or waiting, and can show now: shown: the game is in view, not the menu)?
bool achievements_popup_active(bool shown) {
    double now = seconds();
    if (g_pop >= 0 && now - g_pop_t0 > kPopSeconds) g_pop = -1;
    if (!g_settings.achievements || !g_settings.ach_popups) {  // (off: nothing over the game, none left for later)
        g_pop = -1;
        while (ach_next_popup() >= 0) {}
    } else if (g_pop < 0 && shown) {
        g_pop = ach_next_popup();
        g_pop_t0 = now;
    }
    if (const char *e = getenv("LARECOMP_ACH_POPUP_TEST")) {  // (test: that one shows, from the start)
        static int test = -2;
        if (test == -2) test = atoi(e);
        if (test >= 0 && test < ach_count() && g_pop < 0) g_pop = test, g_pop_t0 = now - 1.0;
    }
    return g_pop >= 0;
}

static float ease(float x) {
    x = x < 0 ? 0 : x > 1 ? 1 : x;
    return x * x * (3 - 2 * x);
}

// Drawn over the game, at the bottom middle: a pause-screen panel, the picture in its box, "Achievement", the name and
// what it was for. Slides up and fades in, stays, fades out.
void achievements_popup_draw(ImVec2 disp, ImFont *font, ImFont *big, float scale) {
    if (g_pop < 0) return;
    const AchInfo *a = ach_info(g_pop);
    if (!a) return;
    float t = (float)(seconds() - g_pop_t0);
    float in = ease(t / 0.35f), out = 1 - ease((t - (float)kPopSeconds + 0.6f) / 0.6f), alpha = in * out;
    if (alpha <= 0) return;
    float k = scale, s_small = font->FontSize * k * 0.62f, s_title = big->FontSize * k * 0.62f, s_desc = font->FontSize * k * 0.72f;
    const char *label = "ACHIEVEMENT";
    char ra_title[128], ra_desc[256];  // (logged in to RetroAchievements: the set's own name and description)
    bool ra = ra_names(a->id, ra_title, sizeof ra_title, ra_desc, sizeof ra_desc);
    const char *title = ra ? ra_title : a->title, *desc = ra ? ra_desc : a->desc;
    float tw = fmaxf(font->CalcTextSizeA(s_small, FLT_MAX, 0, label).x, big->CalcTextSizeA(s_title, FLT_MAX, 0, title).x);
    float dw = font->CalcTextSizeA(s_desc, FLT_MAX, 0, desc).x;
    float maxw = disp.x * 0.62f, icon = 74 * k, pad = 18 * k;
    float textw = fminf(fmaxf(tw, dw), maxw - icon - 3 * pad);
    float w = icon + 3 * pad + textw;
    float h = fmaxf(icon + 2 * pad - 4 * k, s_small + s_title + s_desc + 2 * pad + 6 * k);
    float x = (disp.x - w) * 0.5f, y = disp.y * 0.80f - h + (1 - in) * 30 * k;
    ImDrawList *dl = ImGui::GetForegroundDrawList();
    ImVec2 A(x, y), B(x + w, y + h);
    float cut = 16 * k;
    theme::chamfer_fill(dl, A, B, cut, theme::u32(theme::mp_bg, 0.94f * alpha));
    theme::dot_grid(dl, A, B, 18 * k, theme::u32(theme::mp_line, 0.10f * alpha));
    ImVec4 line = theme::mp_line;
    line.w = alpha;
    theme::chamfer_glow(dl, A, B, cut, line, 2.0f * k, k, alpha);
    // the picture in a box of its own
    ImVec2 ia(x + pad, y + (h - icon) * 0.5f), ib(ia.x + icon, ia.y + icon);
    theme::chamfer_fill(dl, ia, ib, icon * 0.2f, theme::u32(theme::mp_fill, 0.9f * alpha));
    theme::chamfer_line(dl, ia, ib, icon * 0.2f, theme::u32(theme::mp_bright, alpha), 1.6f * k);
    badge(dl, a->badge, ImVec2((ia.x + ib.x) * 0.5f, (ia.y + ib.y) * 0.5f), icon * 0.32f, theme::u32(theme::mp_bright, alpha));
    // the words
    float tx = ib.x + pad, ty = y + (h - (s_small + s_title + s_desc + 6 * k)) * 0.5f;
    dl->AddText(font, s_small, ImVec2(tx, ty), theme::u32(theme::mp_text_dim, alpha), label);
    dl->PushClipRect(ImVec2(tx, y), ImVec2(tx + textw, y + h), true);  // (a long name or description: cut at the edge)
    dl->AddText(big, s_title, ImVec2(tx, ty + s_small + 2 * k), theme::u32(theme::mp_bright, alpha), title);
    dl->AddText(font, s_desc, ImVec2(tx, ty + s_small + s_title + 6 * k), theme::u32(theme::mp_text, alpha), desc);
    dl->PopClipRect();
}
