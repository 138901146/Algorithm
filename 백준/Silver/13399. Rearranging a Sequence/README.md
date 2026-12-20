# [Silver V] Rearranging a Sequence - 13399 

[문제 링크](https://acmicpc.net/problem/13399) 

### 성능 요약

메모리: 1716 KB, 시간: 41 ms, 언어: C11

### 분류

자료 구조, 구현

### 제출 일자

2026년 12월 20일 23:34:41

### 문제 설명

<p>You are given an ordered sequence of integers, (1, 2, 3, . . . , n). Then, a number of requests will&nbsp;be given. Each request specifies an integer in the sequence. You need to move the specified&nbsp;integer to the head of the sequence, leaving the order of the rest untouched. Your task is to find&nbsp;the order of the elements in the sequence after following all the requests successively.</p>

### 입력 

 <p>The input consists of a single test case of the following form.</p>

<pre>n m
e<sub>1</sub>
.
.
.
e<sub>m</sub></pre>

<p>The integer n is the length of the sequence (1 ≤ n ≤ 200000). The integer m is the number&nbsp;of requests (1 ≤ m ≤ 100000). The following m lines are the requests, namely e<sub>1</sub>, . . . , e<sub>m</sub>, one&nbsp;per line. Each request e<sub>i</sub> (1 ≤ i ≤ m) is an integer between 1 and n, inclusive, designating the&nbsp;element to move. Note that, the integers designate the integers themselves to move, not their&nbsp;positions in the sequence.</p>

### 출력 

 <p>Output the sequence after processing all the requests. Its elements are to be output, one per&nbsp;line, in the order in the sequence.</p>

