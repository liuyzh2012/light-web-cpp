#include <iostream>
#include <unordered_map>
#include <mutex>
#include <string>
#include "httplib.h"  // 需要下载 httplib.h 放到同一目录

using namespace std;
using namespace httplib;

// 全局变量存储，使用 mutex 保护
unordered_map<string, string> kv_store;
mutex kv_mutex;

int main() {
    Server svr;

    // 处理 GET /:key 读取变量
    svr.Get(R"(/(.+))", [&](const Request& req, Response& res) {
        string key = req.matches[1];
        lock_guard<mutex> lock(kv_mutex);
        auto it = kv_store.find(key);
        if (it != kv_store.end()) {
            res.set_content(it->second, "text/plain");
        } else {
            res.status = 404;
            res.set_content("Key not found", "text/plain");
        }
    });

    // 处理 POST /:key 设置变量
    svr.Post(R"(/(.+))", [&](const Request& req, Response& res) {
        string key = req.matches[1];
        string value = req.body;  // 请求体作为值
        {
            lock_guard<mutex> lock(kv_mutex);
            kv_store[key] = value;
        }
        res.status = 200;
        res.set_content("OK", "text/plain");
    });

    cout << "Server listening on http://localhost:8080" << endl;
    svr.listen("0.0.0.0", 8080);
    return 0;
}
