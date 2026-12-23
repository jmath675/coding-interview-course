#include <bits/stdc++.h>
#include "check.h"
using namespace std;

using Fetch = function<vector<string>(const string&)>;

string hostOf(const string& url) {
    size_t start = url.find("://");
    start = start == string::npos ? 0 : start + 3;
    return url.substr(start, url.find_first_of("/?#", start) - start);
}

vector<string> crawl(const string& start, const Fetch& fetch, int workers) { throw logic_error("todo"); }

int main() {
    map<string, vector<string>> web{
        {"http://a.com", {"http://a.com/1", "http://a.com/2", "http://b.com/x"}},
        {"http://a.com/1", {"http://a.com/3#top", "http://a.com"}},
        {"http://a.com/2", {"http://a.com/3", "http://a.com/broken"}},
        {"http://a.com/3", {"http://a.com/1"}}};
    atomic<int> calls = 0, live = 0, peak = 0;
    Fetch fetch = [&](const string& url) {
        ++calls;
        int now = ++live, p = peak;
        while (now > p && !peak.compare_exchange_weak(p, now)) {}
        this_thread::sleep_for(30ms);
        --live;
        return web.at(url);                      // throws for the broken page
    };
    vector<string> want{"http://a.com", "http://a.com/1", "http://a.com/2", "http://a.com/3", "http://a.com/broken"};
    CHECK(crawl("http://a.com", fetch, 4) == want);
    CHECK(calls == 5);                           // no page fetched twice
    CHECK(peak >= 2);                            // pages fetched in parallel
    puts("ok");
}
