
void func_800b40(undefined4 param_1,undefined4 param_2)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined4 uStack_16;
  undefined2 uStack_12;
  undefined2 uStack_10;
  undefined4 uStack_e;
  undefined2 uStack_a;
  
  while( true ) {
    if (*(undefined1 **)(unaff_R14 + 0x10) < &uStack0000000000000000) break;
    func_0x00462c60();
  }
  uStack_e = 0;
  uStack_12 = (undefined2)param_2;
  uStack_10 = (undefined2)((dword)param_2 >> 0x10);
  uStack_a = 0xffff;
  uStack_16 = param_1;
  func_7fe100(8,&uStack_16,0xe,0xe,0,0);
  return;
}

