#include <kernel/boot/multiboot2.hpp>
#include <kernel/console/terminal.hpp>
#include <kernel/drivers/framebuffer.hpp>

#include <cstddef>
#include <cstdint>

extern "C" void kernel_main(std::uint32_t magic, std::uintptr_t multibootInfo)
{
    if (magic != Multiboot2::bootMagic || multibootInfo >= identityMapEnd)
    {
        return;
    }

    const auto bootInfo{
        Multiboot2::Information::parse(reinterpret_cast<const std::byte*>(multibootInfo),
                                       identityMapEnd - multibootInfo)
    };
    if (!bootInfo)
    {
        return;
    }

    const auto info{ bootInfo->framebuffer() };
    if (!info || !Framebuffer::isSupported(*info))
    {
        return;
    }

    const Framebuffer framebuffer{ *info };
    Terminal terminal{ framebuffer };

    terminal.writeString("Among all those mortals who grew so wise that they learned the secrets of the gods, none was more\n");
    terminal.writeString("cunning than Daedalus.\n");

    terminal.writeString(" He once built, for King Minos of Crete, a wonderful Labyrinth of winding ways so cunningly tangled\n");
    terminal.writeString("up and twisted around that, once inside, you could never find your way out again without a magic\n");
    terminal.writeString("clue. But the king's favour veered with the wind, and one day he had his master architect\n");
    terminal.writeString("imprisoned in a tower. Daedalus managed to escape from his cell; but it seemed impossible to leave\n");
    terminal.writeString("the island, since every ship that came or went was well guarded by order of the king.\n");

    terminal.writeString(" At length, watching the sea-gulls in the air--the only creatures that were sure of liberty-- he\n");
    terminal.writeString("thought of a plan for himself and his young son Icarus, who was captive with him.\n");

    terminal.writeString(" Little by little, he gathered a store of feathers great and small. He fastened these together with\n");
    terminal.writeString("thread, moulded them in with wax, and so fashioned two great wings like those of a bird. When they\n");
    terminal.writeString("were done, Daedalus fitted them to his own shoulders, and, after one or two efforts, he found that\n");
    terminal.writeString("by waving his arms he could winnow the air and cleave it, as a swimmer does the sea. He held\n");
    terminal.writeString("himself aloft, wavered this way and that with the wind, and at last, like a great fledgling, he\n");
    terminal.writeString("learned to fly.\n");

    terminal.writeString(" Without delay, he fell to work on a pair of wings for the boy Icarus, and taught him carefully how\n");
    terminal.writeString("to use them, bidding him beware of rash adventures among the stars.\n");

    terminal.writeString(" \"Remember,\" said the father, \"never to fly very low or very high, for the fogs about the earth\n");
    terminal.writeString("would weigh you down, and the blaze of the sun will surely cause your feathers to come apart if you\n");
    terminal.writeString("go to near.\"\n");

    terminal.writeString(" For Icarus, these cautions went in at one ear and out by the other. Who could remember to be\n");
    terminal.writeString("careful when he was to fly for the first time? Are birds careful? Not they! And not an idea\n");
    terminal.writeString("remained in the boy's head but the one joy of escape.\n");

    terminal.writeString(" The day came, and the fair wind that was to set them free. The father bird put on his wings, and\n");
    terminal.writeString("while the light urged them to be gone, he waited to see that all was well with Icarus, for the two\n");
    terminal.writeString("could not fly hand in hand. Up they rose, the boy after his father. The hateful ground of Crete\n");
    terminal.writeString("sank beneath them; and the country folk who caught a glimpse of them when they were high above the\n");
    terminal.writeString("treetops took it for a vision of the gods--Apollo, perhaps, with Cupid after him.\n");

    terminal.writeString(" At first there was a terror in the joy. The wide vacancy of the air dazed them--a glance downward\n");
    terminal.writeString("made their brains reel. But when a great wind filled their wings, and Icarus felt himself\n");
    terminal.writeString("sustained, like a halcyon-bird in the hollow of a wave, like a child uplifted by his mother, he\n");
    terminal.writeString("forgot everything in the world but joy. He forgot Crete and the other islands that he had passed\n");
    terminal.writeString("over: he saw but vaguely that winged thing in the distance before him that was his father Daedalus.\n");
    terminal.writeString("He longed for one draught of flight to quench the thirst of his captivity: he stretched out his\n");
    terminal.writeString("arms to the sky and made towards the highest heavens.\n");

    terminal.writeString(" Alas for him! Warmer and warmer grew the air. Those arms, that had seemed to uphold him, relaxed.\n");
    terminal.writeString("His wings wavered, drooped. He fluttered his young hands vainly--he was falling--and in that terror\n");
    terminal.writeString("he remembered. The heat of the sun had melted the wax from his wings; the feathers were falling,\n");
    terminal.writeString("one by one, like snowflakes; and there was none to help.\n");

    terminal.writeString(" He fell like a leaf tossed down the wind, down, down, with one cry that overtook Daedalus far\n");
    terminal.writeString("away. When he returned, and sought high and low for the poor boy, he saw nothing but the bird-like\n");
    terminal.writeString("feathers afloat on the water, and he knew that Icarus was drowned.\n");

    terminal.writeString(" The nearest island he named Icaria, in memory of the child; but he, in heavy grief, went to the\n");
    terminal.writeString("temple of Apollo in Sicily, and there hung up his wings as an offering. Never again did he attempt\n");
    terminal.writeString("to fly.\n");
}
