#!/bin/bash
cd '/mnt/c/Users/Shadow/Desktop/Shadow OS/ShadowOS'

echo "Creating Shadow OS bootable ISO..."
echo ""

# Clean and prepare
rm -f Shadow.iso
mkdir -p iso/boot/grub

# Copy kernel
cp build/kernel.elf iso/boot/

# Create GRUB config
cat > iso/boot/grub/grub.cfg << 'EOF'
set timeout=5
set default=0

menuentry 'Shadow OS' {
    multiboot2 /boot/kernel.elf
    boot
}
EOF

# Create ISO - let grub-mkrescue auto-detect needed modules
grub-mkrescue -o Shadow.iso iso/

echo ""
if [ -f Shadow.iso ]; then
    ls -lh Shadow.iso
    file Shadow.iso
    echo ""
    echo "✓ ISO created successfully!"
else
    echo "✗ ISO creation failed!"
    exit 1
fi
