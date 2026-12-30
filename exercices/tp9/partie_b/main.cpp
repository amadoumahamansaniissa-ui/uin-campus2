#include "tableau_notes.hpp"

#include <cassert>
#include <type_traits>
#include <utility>
#include <vector>

static_assert(std::is_copy_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_assignable_v<TableauNotes>);

int main()
{
    // 1. Construction et initialisation
    TableauNotes a{3};

    a[0] = 12.0;
    a[1] = 15.0;
    a[2] = 9.0;

    // 2. Constructeur de copie
    TableauNotes b = a;
    b[0] = 20.0;

    assert(a[0] == 12.0);

    // 3. Affectation par copie
    TableauNotes c{1};
    c = a;

    assert(c.taille() == 3 && c[2] == 9.0);

    // 4. Auto-affectation par copie
    c = c;

    assert(c.taille() == 3 && c[2] == 9.0);

    // 5. Constructeur de déplacement
    TableauNotes d = std::move(c);

    assert(d.taille() == 3);
    assert(c.taille() == 0);

    // 6. Auto-déplacement
    d = std::move(d);

    assert(d.taille() == 3);

    // 7. Affectation par déplacement
    TableauNotes e{2};
    e = std::move(b);

    assert(e.taille() == 3);
    assert(e[0] == 20.0);
    assert(b.taille() == 0);

    // 8. Utilisation dans un vector avec réallocations
    std::vector<TableauNotes> v;

    for (int i{0}; i < 100; ++i) {
        v.push_back(TableauNotes{50});
    }

    assert(v.size() == 100);

    return 0;
}
