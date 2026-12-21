<h2><a href="https://codeforces.com/contest/1993/problem/F2" target="_blank" rel="noopener noreferrer">1993F2 — Dyn-scripted Robot (Hard Version)</a></h2>

| | |
|---|---|
| **Difficulty** | 2800 |
| **Language** | C++23 (GCC 14-64, msys2) |
| **Verdict** | ✅ Accepted |
| **Problem Link** | [Codeforces 1993F2](https://codeforces.com/contest/1993/problem/F2) |

## Topics
`chinese remainder theorem` `math` `number theory`

---

## Problem Statement

<div class="header"><div class="title">F2. Dyn-scripted Robot (Hard Version)</div><div class="time-limit"><div class="property-title">time limit per test</div>3 seconds</div><div class="memory-limit"><div class="property-title">memory limit per test</div>256 megabytes</div><div class="input-file input-standard"><div class="property-title">input</div>standard input</div><div class="output-file output-standard"><div class="property-title">output</div>standard output</div></div><div><p><span class="tex-font-style-bf">This is the hard version of the problem. The only difference is that in this version $$$k \le 10^{12}$$$. You can make hacks only if both versions of the problem are solved.</span></p><p>Given a $$$w \times h$$$ rectangle on the $$$Oxy$$$ plane, with points $$$(0, 0)$$$ at the bottom-left and $$$(w, h)$$$ at the top-right of the rectangle.</p><p>You also have a robot initially at point $$$(0, 0)$$$ and a script $$$s$$$ of $$$n$$$ characters. Each character is either <span class="tex-font-style-tt">L</span>, <span class="tex-font-style-tt">R</span>, <span class="tex-font-style-tt">U</span>, or <span class="tex-font-style-tt">D</span>, which tells the robot to move left, right, up, or down respectively.</p><p>The robot can only move inside the rectangle; otherwise, it will change the script $$$s$$$ as follows:</p><ul> <li> If it tries to move outside a vertical border, it changes all <span class="tex-font-style-tt">L</span> characters to <span class="tex-font-style-tt">R</span>'s (and vice versa, all <span class="tex-font-style-tt">R</span>'s to <span class="tex-font-style-tt">L</span>'s). </li><li> If it tries to move outside a horizontal border, it changes all <span class="tex-font-style-tt">U</span> characters to <span class="tex-font-style-tt">D</span>'s (and vice versa, all <span class="tex-font-style-tt">D</span>'s to <span class="tex-font-style-tt">U</span>'s). </li></ul><p>Then, it will execute the changed script starting from the character which it couldn't execute.</p><center> <img class="tex-graphics" src="https://espresso.codeforces.com/44058d13574b8a336b6b4ffc319b349c0a98032e.png" style="max-width: 100.0%;max-height: 100.0%;" width="454px"> <span class="tex-font-size-normal">An example of the robot's movement process, $$$s = \texttt{"ULULURD"}$$$</span> </center><p>The script $$$s$$$ will be executed for $$$k$$$ times continuously. All changes to the string $$$s$$$ will be retained even when it is repeated. During this process, how many times will the robot move to the point $$$(0, 0)$$$ in total? <span class="tex-font-style-bf">Note that the initial position does NOT count</span>.</p></div><div class="input-specification"><div class="section-title">Input</div><p>The first line contains a single integer $$$t$$$ ($$$1 \le t \le 10^4$$$) — the number of test cases.</p><p>The first line of each test case contains four integers $$$n$$$, $$$k$$$, $$$w$$$, and $$$h$$$ ($$$1 \le n, w, h \le 10^6$$$; $$$1 \le k \le 10^{12}$$$).</p><p>The second line contains a single string $$$s$$$ of size $$$n$$$ ($$$s_i \in \{\texttt{L}, \texttt{R}, \texttt{U}, \texttt{D}\}$$$) — the script to be executed.</p><p>It is guaranteed that the sum of $$$n$$$ over all test cases does not exceed $$$10^6$$$.</p></div><div class="output-specification"><div class="section-title">Output</div><p>For each test case, print a single integer — the number of times the robot reaches $$$(0, 0)$$$ when executing script $$$s$$$ for $$$k$$$ times continuously.</p></div><div class="sample-tests"><div class="section-title">Example</div><div class="sample-test"><div class="input"><div class="title">Input<div title="Copy" data-clipboard-target="#id008936391106250136" id="id003039779588115207" class="input-output-copier">Copy</div></div><pre data-content="6
2 4 2 2
UR
4 2 1 1
LLDD
6 3 3 1
RLRRRL
5 6 3 3
RUURD
7 5 3 4
RRDLUUU
7 123456789999 3 2
ULULURD
" id="id008936391106250136"><div class="test-example-line test-example-line-even test-example-line-0">6</div><div class="test-example-line test-example-line-odd test-example-line-1">2 4 2 2</div><div class="test-example-line test-example-line-odd test-example-line-1">UR</div><div class="test-example-line test-example-line-even test-example-line-2">4 2 1 1</div><div class="test-example-line test-example-line-even test-example-line-2">LLDD</div><div class="test-example-line test-example-line-odd test-example-line-3">6 3 3 1</div><div class="test-example-line test-example-line-odd test-example-line-3">RLRRRL</div><div class="test-example-line test-example-line-even test-example-line-4">5 6 3 3</div><div class="test-example-line test-example-line-even test-example-line-4">RUURD</div><div class="test-example-line test-example-line-odd test-example-line-5">7 5 3 4</div><div class="test-example-line test-example-line-odd test-example-line-5">RRDLUUU</div><div class="test-example-line test-example-line-even test-example-line-6">7 123456789999 3 2</div><div class="test-example-line test-example-line-even test-example-line-6">ULULURD</div></pre></div><div class="output"><div class="title">Output<div title="Copy" data-clipboard-target="#id005928355982188859" id="id006661992223655853" class="input-output-copier">Copy</div></div><pre id="id005928355982188859">1
4
3
1
1
41152263332
</pre></div></div></div><div class="note"><div class="section-title">Note</div><p>In the first test case, the robot only moves up and right for the first two executions. After that, it occupies the position $$$(2, 2)$$$. For the next two executions, it moves down and left and finishes at $$$(0, 0)$$$. So the answer is $$$1$$$.</p><p>In the second test case, each time executing the script the robot visits the origin twice. And since $$$k=2$$$, it visits the origin $$$2 \cdot 2 = 4$$$ times overall. </p><center> <img class="tex-graphics" src="https://espresso.codeforces.com/4fc54bd5ef19b611fe31366a3ac8c0ccfa7bf1f1.png" style="max-width: 100.0%;max-height: 100.0%;" width="454px"> </center><p>In the third test case, the visualization is shown as below: </p><center> <img class="tex-graphics" src="https://espresso.codeforces.com/fbf49c7b363f655844f0192b2cbc3766a46aaa29.png" style="max-width: 100.0%;max-height: 100.0%;" width="454px"> </center></div>