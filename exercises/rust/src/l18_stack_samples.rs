#[derive(Debug, PartialEq)]
pub enum Event {
    Start(u64, String),
    End(u64, String),
}

pub fn to_events(samples: &[(u64, Vec<&str>)]) -> Vec<Event> {
    todo!()
}

#[test]
fn l18() {
    let start = |ts, name: &str| Event::Start(ts, name.to_string());
    let end = |ts, name: &str| Event::End(ts, name.to_string());
    let samples = [(1, vec!["main"]), (2, vec!["main", "f", "g"]), (3, vec!["main", "h"]), (4, vec![])];
    assert_eq!(to_events(&samples), [
        start(1, "main"), start(2, "f"), start(2, "g"),
        end(3, "g"), end(3, "f"), start(3, "h"),
        end(4, "h"), end(4, "main"),
    ]);
    // recursion: the same name at different depths is a different call
    let recursive = [(1, vec!["f"]), (2, vec!["f", "f"]), (3, vec!["f"])];
    assert_eq!(to_events(&recursive), [start(1, "f"), start(2, "f"), end(3, "f")]);
    assert!(to_events(&[]).is_empty());
}
