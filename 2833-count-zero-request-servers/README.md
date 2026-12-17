<h2><a href="https://leetcode.com/problems/count-zero-request-servers">Count Zero Request Servers</a></h2> <img src='https://img.shields.io/badge/Difficulty-Medium-orange' alt='Difficulty: Medium' /><hr><p>You are given an integer <code>n</code> denoting the total number of servers and a <strong>2D</strong> <strong>0-indexed </strong>integer array <code>logs</code>, where <code>logs[i] = [server_id, time]</code> denotes that the server with id <code>server_id</code> received a request at time <code>time</code>.</p>

<p>You are also given an integer <code>x</code> and a <strong>0-indexed</strong> integer array <code>queries</code>.</p>

<p>Return <em>a <strong>0-indexed</strong> integer array</em> <code>arr</code> <em>of length</em> <code>queries.length</code> <em>where</em> <code>arr[i]</code> <em>represents the number of servers that <strong>did not receive</strong> any requests during the time interval</em> <code>[queries[i] - x, queries[i]]</code>.</p>

<p>Note that the time intervals are inclusive.</p>

<p>&nbsp;</p>
<p><strong class="example">Example 1:</strong></p>

<pre>
<strong>Input:</strong> n = 3, logs = [[1,3],[2,6],[1,5]], x = 5, queries = [10,11]
<strong>Output:</strong> [1,2]
<strong>Explanation:</strong> 
For queries[0]: The servers with ids 1 and 2 get requests in the duration of [5, 10]. Hence, only server 3 gets zero requests.
For queries[1]: Only the server with id 2 gets a request in duration of [6,11]. Hence, the servers with ids 1 and 3 are the only servers that do not receive any requests during that time period.

</pre>

<p><strong class="example">Example 2:</strong></p>

<pre>
<strong>Input:</strong> n = 3, logs = [[2,4],[2,1],[1,2],[3,1]], x = 2, queries = [3,4]
<strong>Output:</strong> [0,1]
<strong>Explanation:</strong> 
For queries[0]: All servers get at least one request in the duration of [1, 3].
For queries[1]: Only server with id 3 gets no request in the duration [2,4].

</pre>

<p>&nbsp;</p>
<p><strong>Constraints:</strong></p>

<ul>
	<li><code>1 &lt;= n &lt;= 10<sup>5</sup></code></li>
	<li><code>1 &lt;= logs.length &lt;= 10<sup>5</sup></code></li>
	<li><code>1 &lt;= queries.length &lt;= 10<sup>5</sup></code></li>
	<li><code><font face="monospace">logs[i].length == 2</font></code></li>
	<li><code>1 &lt;= logs[i][0] &lt;= n</code></li>
	<li><code>1 &lt;= logs[i][1] &lt;= 10<sup>6</sup></code></li>
	<li><code>1 &lt;= x &lt;= 10<sup>5</sup></code></li>
	<li><code>x &lt;&nbsp;queries[i]&nbsp;&lt;= 10<sup>6</sup></code></li>
</ul>


---

## Solution walkthrough

### Pattern: Offline queries + sorting + sliding window
Sort request logs by time. Sort query indices by query time while preserving their original positions. Maintain a sliding time window [q-x, q] over the sorted logs.

- Move the right pointer while log time <= q, adding server IDs to frequency counts.
- Move the left pointer while log time < q-x, removing expired logs.
- Track how many distinct servers are active in the window.
- The number of servers with zero requests is n-active.
- Store the result at the original query index.

The strict comparison on the left is important because the interval includes q-x.

### Dry run
For n=3, logs=[[1,3],[2,6],[1,5]], x=5:
- Query q=10 → window [5,10] includes servers 1 and 2; zero-request servers = 1.
- Query q=11 → window [6,11] includes server 2; zero-request servers = 2.
Answer: **[1,2]**.

### Complexity
Let L be the number of logs and Q the number of queries.
- **Time:** O(L log L + Q log Q + L + Q), due to sorting and one-pass pointer movement.
- **Auxiliary space:** O(L+Q+n) for sorted logs, query indices, counts and answers.

### Edge cases
Logs exactly at q-x or q are included; multiple logs from the same server count as one active server; queries may be given in arbitrary order; a server can enter and later leave the active window.

### Takeaway
When many interval queries are asked over the same timestamped data, sorting the queries and maintaining a moving window can avoid independently scanning all logs for every query.