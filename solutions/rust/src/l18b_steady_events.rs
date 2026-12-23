pub fn steady_events(samples: &[String], n: i64) -> Vec<String> {
    let mut events = Vec::new();
    let mut open: Vec<(&str, i64)> = Vec::new(); // name, samples in a row
    for line in samples {
        let mut words = line.split_whitespace();
        let ts = words.next().unwrap();
        let stack: Vec<&str> = words.collect();
        let same = open.iter().zip(&stack).take_while(|(a, b)| a.0 == **b).count();
        for (name, seen) in open.drain(same..).rev() {
            if seen >= n {
                events.push(format!("end {ts} {name}"));
            }
        }
        open.extend(stack[same..].iter().map(|&name| (name, 0)));
        for (name, seen) in &mut open {
            *seen += 1;
            if *seen == n {
                events.push(format!("start {ts} {name}"));
            }
        }
    }
    events
}

#[test]
fn l18b() {
    assert_eq!(steady_events(&["1 main".to_string(), "2 main f".to_string(), "3 main f g".to_string(), "4 main".to_string()], 2), vec!["start 2 main".to_string(), "start 3 f".to_string(), "end 4 f".to_string()]);
    assert_eq!(steady_events(&["1 main".to_string(), "2 main f".to_string(), "3 main h".to_string(), "4".to_string()], 1), vec!["start 1 main".to_string(), "start 2 f".to_string(), "end 3 f".to_string(), "start 3 h".to_string(), "end 4 h".to_string(), "end 4 main".to_string()]);
    assert_eq!(steady_events(&["1 f".to_string(), "2 f f".to_string(), "3 f f".to_string()], 2), vec!["start 2 f".to_string(), "start 3 f".to_string()]);
    assert_eq!(steady_events(&["1 a".to_string(), "2 b".to_string(), "3 a".to_string()], 2), Vec::<String>::new());
    assert_eq!(steady_events(&[], 3), Vec::<String>::new());
}
