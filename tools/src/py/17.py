#@solution
from concurrent.futures import FIRST_COMPLETED, ThreadPoolExecutor, wait
from urllib.parse import urlsplit

def crawl(start: str, fetch, workers: int = 8) -> list[str]:
    host = urlsplit(start).netloc
    seen = {start}                                  # touched only by this thread
    with ThreadPoolExecutor(max_workers=workers) as pool:
        running = {pool.submit(fetch, start)}
        while running:
            done, running = wait(running, return_when=FIRST_COMPLETED)
            for job in done:
                try:
                    links = job.result()
                except Exception:
                    continue                        # one bad page must not stop the crawl
                for link in links:
                    link = link.split("#")[0]
                    if urlsplit(link).netloc == host and link not in seen:
                        seen.add(link)              # mark before submitting
                        running.add(pool.submit(fetch, link))
    return sorted(seen)
#@stub
def crawl(start: str, fetch, workers: int = 8) -> list[str]:
    raise NotImplementedError
#@end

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
