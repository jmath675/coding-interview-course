def crawl(start: str, fetch, workers: int = 8) -> list[str]:
    raise NotImplementedError

def tests():
    import threading, time
    web = {
        "http://a.com": ["http://a.com/1", "http://a.com/2", "http://b.com/x"],
        "http://a.com/1": ["http://a.com/3#top", "http://a.com"],
        "http://a.com/2": ["http://a.com/3", "http://a.com/broken"],
        "http://a.com/3": ["http://a.com/1"],
    }
    calls, lock, live, peak = [], threading.Lock(), 0, 0
    def fetch(url):
        nonlocal live, peak
        with lock:
            calls.append(url); live += 1; peak = max(peak, live)
        time.sleep(0.03)
        with lock:
            live -= 1
        if url not in web:
            raise IOError(url)
        return web[url]
    got = crawl("http://a.com", fetch, 4)
    assert got == ["http://a.com", "http://a.com/1", "http://a.com/2", "http://a.com/3", "http://a.com/broken"]
    assert len(calls) == len(set(calls)), "a page was fetched twice"
    assert peak >= 2, "pages were fetched one at a time"

if __name__ == "__main__":
    tests()
    print("ok")
