pub type Links = Result<Vec<String>, String>;

fn host_of(url: &str) -> &str {
    let rest = url.split_once("://").map_or(url, |(_, rest)| rest);
    rest.split(['/', '?', '#']).next().unwrap_or("")
}

//@solution
use std::collections::{BTreeSet, VecDeque};
use std::sync::{Condvar, Mutex};

struct State {
    seen: BTreeSet<String>,
    todo: VecDeque<String>,
    unfinished: usize, // queued + being fetched
}

pub fn crawl(start: &str, fetch: impl Fn(&str) -> Links + Sync, workers: usize) -> Vec<String> {
    let host = host_of(start);
    let state = Mutex::new(State {
        seen: BTreeSet::from([start.to_string()]),
        todo: VecDeque::from([start.to_string()]),
        unfinished: 1,
    });
    let changed = Condvar::new();

    let work = || loop {
        let guard = state.lock().unwrap();
        let mut guard = changed
            .wait_while(guard, |s| s.todo.is_empty() && s.unfinished > 0)
            .unwrap();
        let Some(url) = guard.todo.pop_front() else { return }; // nothing left anywhere
        drop(guard); // never hold the lock during I/O
        let links = fetch(&url).unwrap_or_default();
        let mut guard = state.lock().unwrap();
        for link in links {
            let link = link.split('#').next().unwrap().to_string();
            if host_of(&link) == host && guard.seen.insert(link.clone()) {
                guard.unfinished += 1;
                guard.todo.push_back(link);
            }
        }
        guard.unfinished -= 1; // only after its children are counted
        changed.notify_all();
    };
    std::thread::scope(|s| {
        for _ in 0..workers {
            s.spawn(&work);
        }
    }); // scope joins every thread
    state.into_inner().unwrap().seen.into_iter().collect()
}
//@stub
pub fn crawl(start: &str, fetch: impl Fn(&str) -> Links + Sync, workers: usize) -> Vec<String> {
    todo!()
}
//@end

#[test]
fn l17() {
    use std::sync::atomic::{AtomicUsize, Ordering::SeqCst};
    let (calls, live, peak) = (AtomicUsize::new(0), AtomicUsize::new(0), AtomicUsize::new(0));
    let fetch = |url: &str| -> Links {
        calls.fetch_add(1, SeqCst);
        peak.fetch_max(live.fetch_add(1, SeqCst) + 1, SeqCst);
        std::thread::sleep(std::time::Duration::from_millis(30));
        live.fetch_sub(1, SeqCst);
        let links: &[&str] = match url {
            "http://a.com" => &["http://a.com/1", "http://a.com/2", "http://b.com/x"],
            "http://a.com/1" => &["http://a.com/3#top", "http://a.com"],
            "http://a.com/2" => &["http://a.com/3", "http://a.com/broken"],
            "http://a.com/3" => &["http://a.com/1"],
            _ => return Err("not found".into()),
        };
        Ok(links.iter().map(|s| s.to_string()).collect())
    };
    let got = crawl("http://a.com", fetch, 4);
    assert_eq!(got, ["http://a.com", "http://a.com/1", "http://a.com/2", "http://a.com/3", "http://a.com/broken"]);
    assert_eq!(calls.load(SeqCst), 5, "a page was fetched twice");
    assert!(peak.load(SeqCst) >= 2, "pages were fetched one at a time");
}
