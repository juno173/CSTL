返回值意义：
  0：正常
  -1：内存分配问题，通常是malloc或realloc失败，即内存不够
  -2：越界
  -3：意料之外的输入，请检查调用函数时传入的参数是否有意义
  NULL：未找到目标或未成功生成目标，可能是malloc失败，find/at时越界，传入参数无意义
指令：
  make编译所有文件
  make test运行所有测试程序
  make run运行example文件下的程序
  make clean清理编译文件与应用程序
注意：
  1.ops中的destroy需保证释放内存后指针为NULL
  2.ops中的copy内存分配失败退出前，需free已经分配的内存
  3.ops中的destroy和copy总是该同时出现，不能仅有其中一个