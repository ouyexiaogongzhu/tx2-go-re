
void func_801760(uint param_1,undefined2 param_2,undefined2 param_3,undefined8 param_4,
                undefined8 param_5)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined4 uStack_10;
  undefined2 uStack_c;
  undefined2 uStack_a;
  
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
    param_1 = param_1 & 0xffffffff;
  }
  _uStack_10 = CONCAT26(param_3,CONCAT24(param_2,2));
  func_801480(param_1,0x2d,&uStack_10,8,8,param_4,param_5);
  return;
}

