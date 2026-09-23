	#include <iostream>
	// [读码思考] src/ 下这个 Hello World 可执行文件（target 名 myMuduo）和 app/http_server 是什么关系？它是网络库的入口骨架、脚手架残留，还是故意留给学习者的空白练习位？
	int main(){
		std::cout<<"Hello World\n";
		// [读码思考] 本 target 只 include 了 ../include 却没有链接 MUDUO_LIB/HTTP_LIB —— 如果在这里写网络代码，构建上会缺什么？为什么现在这个空壳能编过？
		return 0;
	}
