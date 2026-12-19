# v0.9.11-beta.2 — unified Controls TEST

Functional accepted base: v0.9.10. Controller assignment from beta.1 remains experimental and unchanged; this build changes its presentation only.

## Controls

Keyboard and controller shortcuts appear beside each other in one **Action / Keyboard / Controller** table, including menu toggle, F1-F4 actions and Weapon1-8/F5-F12. Click **Assign** or the current controller binding to capture a replacement. Press/release a button, or hold one and press another for a combination. Successful capture enables and saves the binding. **X** clears it. Status and Cancel appear above the table.

Menu keyboard reassignment remains available in the Keyboard column. Other keyboard shortcuts keep their existing behavior. Slot selection, enable/automatic detection switches and manual dropdowns remain under **Advanced controller settings**. Ground/drop tests and their shortcuts stay in **Experimental**.

Existing INI and bindings are retained. Native delivery, AUTO, keyboard routing, renderer, updater and compatibility checks are unchanged. XInput visibility is still required; this build does not claim to fix a controller transport issue. Physical8BitDo validation is pending.

## Check

Open Controls and confirm the three columns are readable. Assign ammo, close the menu and test once per press. Check combination, Cancel, Clear, menu toggle and saved bindings after restart. Ground/drop retain their prior experimental status. CPU menu checks at640x480,900x720,1280x900 do not replace the in-game trial.

ZIP contains only dxgi.dll and QProtocol.asi at root. Keep the existing QProtocol.ini. No automatic installation/game launch; stable v0.9.10 remains Latest.
