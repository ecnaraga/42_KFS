void die(void)
{
	asm volatile("hlt");
	asm volatile("jmp die");
}