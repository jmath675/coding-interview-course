pub type Links = Result<Vec<String>, String>;

fn host_of(url: &str) -> &str {
    let rest = url.split_once("://").map_or(url, |(_, rest)| rest);
    rest.split(['/', '?', '#']).next().unwrap_or("")
}

pub fn crawl(start: &str, fetch: impl Fn(&str) -> Links + Sync, workers: usize) -> Vec<String> {
    todo!()
}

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
