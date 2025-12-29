⚡ Epoll-Driven Redis-Compatible Store (C++17)

A from-scratch, event-driven key–value database written in C++17 — designed to explore what happens beneath Redis, not just at the API layer.

This project walks through building a database that speaks the Redis protocol, manages connections efficiently, and stays simple enough to understand end-to-end.

🎯 Goals

Understand event-driven server architecture

Learn the Redis wire protocol (RESP)

Build correctness first, optimize intentionally

Show how a single thread can still scale

No copy-paste. No frameworks doing the heavy lifting. Just systems thinking.

🚀 Highlights
🧵 Single-Threaded, Event-Driven

All networking runs through:

non-blocking sockets

kernel notifications via epoll

per connection state machines

No thread-per-client, no locks just one loop orchestrating everything.

📡 Redis Protocol Support (redis-cli friendly)

The server speaks RESP, so regular Redis tools work:

structured frames instead of ad-hoc text

incremental parsing

proper error responses

handling fragmented packets safely

If the client behaves, we behave. If not, we fail loudly and predictably.

⏳ Expiration & TTL Semantics

Support for expiration flows:

SET key value EX <sec>
TTL key
PERSIST key


Expiration is evaluated lazily to avoid unnecessary work, mirroring Redis behavior.

🧠 In-Memory Engine

A simple dictionary-backed store that:

isolates storage from networking

keeps code understandable

makes later features easy to add

The database layer doesn’t care how requests arrive.

🔍 How the Server Flows
redis-cli
   ↓
TCP connection
   ↓
epoll event loop
   ↓
connection buffer + parser
   ↓
command executor
   ↓
data store


The loop only wakes up when something meaningful happens saving CPU and letting the kernel schedule work efficiently.

🧪 Quick Demo
127.0.0.1:6379> SET x 42 EX 10
OK

127.0.0.1:6379> GET x
"42"

127.0.0.1:6379> TTL x
(integer) 7

🛠️ Building & Running
Requirements

Linux / WSL

g++ (C++17+)

redis-cli

Build
make


(or the build script you use)

Run
./build/redis_v2

Connect
redis-cli -p 6379

