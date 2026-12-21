
void func_8068c0(uint param_1,undefined1 param_2,undefined8 param_3,undefined8 param_4)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined1 uStack_9;
  
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
    param_1 = param_1 & 0xffffffff;
  }
  uStack_9 = param_2;
  func_801480(param_1,0,&uStack_9,1,1,param_3,param_4);
  return;
}

