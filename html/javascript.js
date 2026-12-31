function selectValue(key, value, elementId)
{
	var dropdown = document.getElementById('d_' + elementId);
	if (!dropdown)
	{
		return;
	}
	dropdown.classList.remove('show');
	var dropdownElements = dropdown.childNodes;
	for (var i = 0; i < dropdownElements.length; ++i)
	{
		var element = dropdownElements[i];
		element.classList.remove('selected_option');
		var attributes = element.attributes;
		if (attributes.key.value == key)
		{
			element.classList.add('selected_option');
		}
	}

	var textElement = document.getElementById('skip_' + elementId);
	if (!textElement)
	{
		return;
	}
	textElement.value = value;

	var keyElement = document.getElementById(elementId);
	if (!keyElement)
	{
		return;
	}
	keyElement.value = key;
	keyElement.onchange();
}

function selectMultipleValue(changedKey, elementId, none, several)
{
	var dropdown = document.getElementById('d_' + elementId);
	if (!dropdown)
	{
		return;
	}
	var keyElement = document.getElementById(elementId);
	if (!keyElement)
	{
		return;
	}
	var valueElement = document.getElementById('skip_' + elementId);
	if (!valueElement)
	{
		return;
	}
	var dropdownElements = dropdown.childNodes;
	var key = keyElement.value;
	var value = valueElement.value;
	for (var i = 0; i < dropdownElements.length; ++i)
	{
		var element = dropdownElements[i];
		var attributes = element.attributes;
		if (attributes.key.value != changedKey)
		{
			continue;
		}

		if (element.classList.contains('selected_option'))
		{
			key &= ~changedKey;
		}
		else
		{
			key |= changedKey;
		}
	}

	var optionsCount = 0;
	for (var i = 0; i < dropdownElements.length; ++i)
	{
		var element = dropdownElements[i];
		var attributes = element.attributes;
		if ((key & attributes.key.value) == attributes.key.value)
		{
			element.classList.add('selected_option');
			value = element.textContent;
			++optionsCount;
		}
		else
		{
			element.classList.remove('selected_option');
		}
	}

	var textElement = document.getElementById('skip_' + elementId);
	if (!textElement)
	{
		return;
	}

	switch(optionsCount)
	{
		case 0:
			textElement.value = none;
			break;

		case 1:
			textElement.value = value;
			break;

		default:
			textElement.value = several;
			break;
	}

	keyElement.value = key;
	keyElement.onchange();
}

window.addEventListener('click', function(event) {
	for (const select of document.querySelectorAll('.dropdown'))
	{
		if (!select.contains(event.target))
		{
			select.classList.remove('show');
		}
	}
}, true);

function toggleClass(elementId, name)
{
	var element = document.getElementById(elementId);
	if (!element)
	{
		return;
	}
	element.classList.toggle(name);
}

function modifierKeyPressed(event)
{
	// uses the modifier keys stored at pointerdown on a layout item (if any)
	return layoutModifierPressed(event);
}

function onClickWithoutMenu(event, identifier)
{
	if (!modifierKeyPressed(event))
	{
		return false;
	}
	rotateObject(identifier);
	return false;
}

function onClickWithMenu(event, identifier)
{
	if (!modifierKeyPressed(event))
	{
		return showOnClickMenu(event, identifier);
	}
	rotateObject(identifier);
	return false;
}

function rotateObject(identifier)
{
	var url = "/?cmd=rotate&" + parseObjectIdentifier(identifier);
	fireRequestAndForget(url);
}

function changeLayoutItemType(identifier, forward)
{
	var dataArray = identifier.split('_');
	if (dataArray[0] !== 't')
	{
		// changing the type is only implemented for tracks
		return;
	}
	var url = "/?cmd=tracktype&track=" + dataArray[1] + "&forward=" + (forward ? "1" : "0");
	fireRequestAndForget(url);
}

// Layout editing with Pointer Events:
// - Shift+click:  rotate layout item
// - Ctrl+click:   select / unselect layout item (Cmd+click on macOS)
// - Ctrl+Shift+click:     change track to next type
// - Ctrl+Alt+Shift+click: change track to previous type
// - Ctrl+move:    move layout item (Cmd+move on macOS). If the item is selected, all selected items are moved.
//                 Moving without Ctrl / Cmd is not possible.
// - Esc or click on empty layout area: clear selection
// - Ctrl+Del:     delete all selected layout items (Cmd+Del / Cmd+Backspace on macOS)
var layoutEdgeLength = 36;
var layoutDragThreshold = 5;
var layoutSelection = new Set();
var layoutDrag = null;
// selection rectangle (Ctrl+move on empty layout area)
var layoutSelectRect = null;
var layoutSuppressClick = false;
// modifier keys pressed at pointerdown on a layout item. They are used for the whole click
// (pointerdown, pointerup, click), so pressing or releasing a key during the click has no effect.
var layoutPointerModifiers = null;

function getModifiers(event)
{
	return {
		shiftKey: event.shiftKey,
		ctrlKey: event.ctrlKey,
		altKey: event.altKey,
		metaKey: event.metaKey
	};
}

function layoutEffectiveModifiers(event)
{
	if (layoutPointerModifiers)
	{
		return layoutPointerModifiers;
	}
	return getModifiers(event);
}

function layoutModifierPressed(event)
{
	var modifiers = layoutEffectiveModifiers(event);
	return (modifiers.shiftKey || modifiers.ctrlKey || modifiers.altKey || modifiers.metaKey);
}

function getLayoutItem(target)
{
	if ((!target) || (!target.closest))
	{
		return null;
	}
	var item = target.closest('.layout_item');
	if (!item)
	{
		return null;
	}
	var layout = document.getElementById('layout');
	if ((!layout) || (!layout.contains(item)))
	{
		return null;
	}
	return item;
}

function isRealLayer()
{
	var layer = document.getElementById('s_layer');
	return (layer && (parseInt(layer.value) > 0));
}

function toggleLayoutSelection(item)
{
	if (layoutSelection.has(item.id))
	{
		layoutSelection.delete(item.id);
		item.classList.remove('layout_item_selected');
	}
	else
	{
		layoutSelection.add(item.id);
		item.classList.add('layout_item_selected');
	}
}

function clearLayoutSelection()
{
	layoutSelection.forEach(function(id) {
		var element = document.getElementById(id);
		if (element)
		{
			element.classList.remove('layout_item_selected');
		}
	});
	layoutSelection.clear();
}

function applyLayoutSelection()
{
	layoutSelection.forEach(function(id) {
		var element = document.getElementById(id);
		if (!element)
		{
			layoutSelection.delete(id);
			return;
		}
		element.classList.add('layout_item_selected');
	});
}

function setLayoutItemsOffset(ids, dx, dy)
{
	var transform = 'translate(' + (dx * layoutEdgeLength) + 'px,' + (dy * layoutEdgeLength) + 'px)';
	ids.forEach(function(id) {
		var element = document.getElementById(id);
		if (element)
		{
			element.style.transform = transform;
		}
	});
}

function resetLayoutItemsOffset(ids)
{
	ids.forEach(function(id) {
		var element = document.getElementById(id);
		if (element)
		{
			element.style.transform = '';
			element.classList.remove('layout_item_moving');
		}
	});
}

function applyLayoutItemsOffset(ids, dx, dy)
{
	// keep the items at the new position until the server sends the updated items
	ids.forEach(function(id) {
		var element = document.getElementById(id);
		if (!element)
		{
			return;
		}
		element.classList.remove('layout_item_moving');
		if (!element.style.transform)
		{
			return; // already updated by server
		}
		element.style.transform = '';
		element.style.left = ((parseInt(element.style.left) || 0) + (dx * layoutEdgeLength)) + 'px';
		element.style.top = ((parseInt(element.style.top) || 0) + (dy * layoutEdgeLength)) + 'px';
	});
}

function moveLayoutItems(ids, dx, dy)
{
	if ((dx == 0) && (dy == 0))
	{
		resetLayoutItemsOffset(ids);
		return;
	}
	var objects = ids.map(function(id) { return parseObjectIdentifier(id).replace('=', ''); });
	var url = '/?cmd=movegroup&ids=' + encodeURIComponent(objects.join(',')) + '&dx=' + dx + '&dy=' + dy;
	var xmlHttp = new XMLHttpRequest();
	xmlHttp.onreadystatechange = function() {
		if (xmlHttp.readyState !== 4)
		{
			return;
		}
		var response = xmlHttp.responseText;
		if ((xmlHttp.status !== 200) || (response[21] != 'i'))
		{
			resetLayoutItemsOffset(ids);
			if (xmlHttp.status === 200)
			{
				addInfoBox(response[21], response.substring(22, response.length - 7));
			}
			return;
		}
		applyLayoutItemsOffset(ids, dx, dy);
	}
	xmlHttp.open('GET', url, true);
	xmlHttp.send(null);
}

// keepUntilPointerUp: the drag object is kept (marked as cancelled) so that the
// following pointerup / click do not select or move anything
function cancelLayoutDrag(keepUntilPointerUp)
{
	if (!layoutDrag)
	{
		return;
	}
	resetLayoutItemsOffset(layoutDrag.ids);
	if (keepUntilPointerUp)
	{
		layoutDrag.cancelled = true;
		return;
	}
	layoutDrag = null;
}

// returns the position of the pointer in layout content coordinates (including scroll offset)
function getLayoutContentPoint(layout, event)
{
	var bounds = layout.getBoundingClientRect();
	return {
		x: event.clientX - bounds.left - layout.clientLeft + layout.scrollLeft,
		y: event.clientY - bounds.top - layout.clientTop + layout.scrollTop
	};
}

function startLayoutSelectRect(event)
{
	if ((!event.ctrlKey) && (!event.metaKey))
	{
		return;
	}
	if ((!event.isPrimary) || (event.button !== 0) || (!isRealLayer()))
	{
		return;
	}
	var layout = document.getElementById('layout');
	if ((!layout) || (!layout.contains(event.target)) || (event.target.closest && event.target.closest('.contextmenu')))
	{
		return;
	}
	var point = getLayoutContentPoint(layout, event);
	// ignore pointerdown on the scrollbars
	if (((point.x - layout.scrollLeft) >= layout.clientWidth) || ((point.y - layout.scrollTop) >= layout.clientHeight))
	{
		return;
	}
	layoutSelectRect = {
		pointerId: event.pointerId,
		startX: point.x,
		startY: point.y,
		x: point.x,
		y: point.y,
		active: false,
		cancelled: false,
		element: null
	};
}

function updateLayoutSelectRect(event)
{
	if (layoutSelectRect.cancelled)
	{
		return;
	}
	var layout = document.getElementById('layout');
	if (!layout)
	{
		cancelLayoutSelectRect();
		return;
	}
	var point = getLayoutContentPoint(layout, event);
	if (!layoutSelectRect.active)
	{
		if ((Math.abs(point.x - layoutSelectRect.startX) < layoutDragThreshold) && (Math.abs(point.y - layoutSelectRect.startY) < layoutDragThreshold))
		{
			return;
		}
		layoutSelectRect.active = true;
		hideAllContextMenus();
		document.body.classList.add('layout_selecting');
		var selection = window.getSelection ? window.getSelection() : null;
		if (selection)
		{
			selection.removeAllRanges();
		}
		try
		{
			layout.setPointerCapture(layoutSelectRect.pointerId);
		}
		catch (e)
		{
			// pointer capture is not essential
		}
	}
	event.preventDefault();
	layoutSelectRect.x = point.x;
	layoutSelectRect.y = point.y;
	var element = layoutSelectRect.element;
	if (!element)
	{
		element = document.createElement('div');
		element.className = 'layout_selection_rect';
		layoutSelectRect.element = element;
	}
	if (!element.isConnected)
	{
		// the layout may have been reloaded by the server meanwhile
		layout.appendChild(element);
	}
	element.style.left = Math.min(layoutSelectRect.startX, point.x) + 'px';
	element.style.top = Math.min(layoutSelectRect.startY, point.y) + 'px';
	element.style.width = Math.abs(point.x - layoutSelectRect.startX) + 'px';
	element.style.height = Math.abs(point.y - layoutSelectRect.startY) + 'px';
}

function removeLayoutSelectRectElement(rect)
{
	document.body.classList.remove('layout_selecting');
	if (rect.element && rect.element.parentNode)
	{
		rect.element.parentNode.removeChild(rect.element);
	}
	rect.element = null;
}

// keepUntilPointerUp: the rectangle object is kept (marked as cancelled) so that the
// following pointerup / click do not select anything
function cancelLayoutSelectRect(keepUntilPointerUp)
{
	if (!layoutSelectRect)
	{
		return;
	}
	removeLayoutSelectRectElement(layoutSelectRect);
	if (keepUntilPointerUp)
	{
		layoutSelectRect.cancelled = true;
		return;
	}
	layoutSelectRect = null;
}

// adds all layout items whose center is inside the rectangle to the selection
function selectLayoutItemsInRect(rect)
{
	var layout = document.getElementById('layout');
	if (!layout)
	{
		return;
	}
	var left = Math.min(rect.startX, rect.x);
	var right = Math.max(rect.startX, rect.x);
	var top = Math.min(rect.startY, rect.y);
	var bottom = Math.max(rect.startY, rect.y);
	var bounds = layout.getBoundingClientRect();
	var offsetX = bounds.left + layout.clientLeft - layout.scrollLeft;
	var offsetY = bounds.top + layout.clientTop - layout.scrollTop;
	var items = layout.querySelectorAll('.layout_item');
	for (var i = 0; i < items.length; ++i)
	{
		var item = items[i];
		if (!item.id)
		{
			continue;
		}
		// the svg is rotated and may be bigger than the item div
		var shape = item.querySelector('svg') || item;
		var itemBounds = shape.getBoundingClientRect();
		if ((itemBounds.width === 0) && (itemBounds.height === 0))
		{
			continue;
		}
		var centerX = itemBounds.left - offsetX + (itemBounds.width / 2);
		var centerY = itemBounds.top - offsetY + (itemBounds.height / 2);
		if ((centerX < left) || (centerY < top) || (centerX > right) || (centerY > bottom))
		{
			continue;
		}
		layoutSelection.add(item.id);
		item.classList.add('layout_item_selected');
	}
}

document.addEventListener('pointerdown', function(event) {
	layoutDrag = null;
	cancelLayoutSelectRect();
	var item = getLayoutItem(event.target);
	if (!item)
	{
		layoutPointerModifiers = null;
		startLayoutSelectRect(event);
		return;
	}
	layoutPointerModifiers = getModifiers(event);
	if (!layoutModifierPressed(event))
	{
		// without modifier key: normal click, moving is not possible
		layoutPointerModifiers = null;
		return;
	}
	// modifier clicks are handled in the click handler, inline handlers must not see them
	event.stopPropagation();
	if ((!layoutPointerModifiers.ctrlKey) && (!layoutPointerModifiers.metaKey))
	{
		return;
	}
	if (layoutPointerModifiers.shiftKey)
	{
		// Ctrl+Shift+click changes the type, no moving
		return;
	}
	if ((!event.isPrimary) || (event.button !== 0) || (!isRealLayer()))
	{
		return;
	}
	var ids = [item.id];
	if (layoutSelection.has(item.id))
	{
		applyLayoutSelection();
		ids = Array.from(layoutSelection);
	}
	layoutDrag = {
		pointerId: event.pointerId,
		itemId: item.id,
		startX: event.clientX,
		startY: event.clientY,
		ids: ids,
		moving: false,
		cancelled: false,
		dx: 0,
		dy: 0
	};
}, true);

document.addEventListener('pointermove', function(event) {
	if (layoutSelectRect && (event.pointerId === layoutSelectRect.pointerId))
	{
		updateLayoutSelectRect(event);
		return;
	}
	if ((!layoutDrag) || (event.pointerId !== layoutDrag.pointerId))
	{
		return;
	}
	var moveX = event.clientX - layoutDrag.startX;
	var moveY = event.clientY - layoutDrag.startY;
	if (!layoutDrag.moving)
	{
		if ((Math.abs(moveX) < layoutDragThreshold) && (Math.abs(moveY) < layoutDragThreshold))
		{
			return;
		}
		layoutDrag.moving = true;
		hideAllContextMenus();
		layoutDrag.ids.forEach(function(id) {
			var element = document.getElementById(id);
			if (element)
			{
				element.classList.add('layout_item_moving');
			}
		});
	}
	event.preventDefault();
	var dx = Math.round(moveX / layoutEdgeLength);
	var dy = Math.round(moveY / layoutEdgeLength);
	if ((dx === layoutDrag.dx) && (dy === layoutDrag.dy))
	{
		return;
	}
	layoutDrag.dx = dx;
	layoutDrag.dy = dy;
	setLayoutItemsOffset(layoutDrag.ids, dx, dy);
});

document.addEventListener('pointerup', function(event) {
	if (layoutSelectRect && (event.pointerId === layoutSelectRect.pointerId))
	{
		var rect = layoutSelectRect;
		layoutSelectRect = null;
		removeLayoutSelectRectElement(rect);
		if ((!rect.active) && (!rect.cancelled))
		{
			return;
		}
		event.stopPropagation();
		// suppress the click event that follows this pointerup
		layoutSuppressClick = true;
		setTimeout(function() { layoutSuppressClick = false; }, 0);
		if (!rect.cancelled)
		{
			selectLayoutItemsInRect(rect);
		}
		return;
	}
	if (layoutPointerModifiers)
	{
		// the click event follows in the same task, clear afterwards if no click arrives
		setTimeout(function() { layoutPointerModifiers = null; }, 0);
	}
	var drag = null;
	if (layoutDrag && (event.pointerId === layoutDrag.pointerId))
	{
		drag = layoutDrag;
		layoutDrag = null;
	}
	if ((!drag) || ((!drag.moving) && (!drag.cancelled)))
	{
		// no move: Ctrl+click / Shift+click is handled in the click handler
		if (layoutModifierPressed(event) && getLayoutItem(event.target))
		{
			event.stopPropagation();
		}
		return;
	}
	event.stopPropagation();
	// suppress the click event that follows this pointerup
	layoutSuppressClick = true;
	setTimeout(function() { layoutSuppressClick = false; }, 0);
	if (drag.cancelled)
	{
		return;
	}
	moveLayoutItems(drag.ids, drag.dx, drag.dy);
}, true);

// prevent text selection and native drag and drop of the browser while moving
// layout items or drawing the selection rectangle. Otherwise the browser cancels
// the pointer (pointercancel) and no further pointermove events arrive.
document.addEventListener('mousedown', function(event) {
	if (layoutDrag || layoutSelectRect)
	{
		event.preventDefault();
	}
}, true);

document.addEventListener('dragstart', function(event) {
	if (layoutDrag || layoutSelectRect)
	{
		event.preventDefault();
	}
}, true);

document.addEventListener('pointercancel', function(event) {
	layoutPointerModifiers = null;
	if (layoutSelectRect && (event.pointerId === layoutSelectRect.pointerId))
	{
		cancelLayoutSelectRect();
		return;
	}
	if ((!layoutDrag) || (event.pointerId !== layoutDrag.pointerId))
	{
		return;
	}
	cancelLayoutDrag();
}, true);

window.addEventListener('blur', function() {
	layoutPointerModifiers = null;
	cancelLayoutSelectRect();
	cancelLayoutDrag();
});

document.addEventListener('click', function(event) {
	var modifiers = layoutEffectiveModifiers(event);
	if (layoutPointerModifiers)
	{
		// inline click handlers run after this handler and still need the stored modifiers
		setTimeout(function() { layoutPointerModifiers = null; }, 0);
	}
	if (layoutSuppressClick)
	{
		layoutSuppressClick = false;
		event.stopPropagation();
		event.preventDefault();
		return;
	}
	var item = getLayoutItem(event.target);
	if (!item)
	{
		var layout = document.getElementById('layout');
		if (layout && (event.target === layout) && (!layoutModifierPressed(event)))
		{
			clearLayoutSelection();
		}
		return;
	}
	if (!layoutModifierPressed(event))
	{
		return;
	}
	event.stopPropagation();
	event.preventDefault();
	hideAllContextMenus();
	if ((modifiers.ctrlKey || modifiers.metaKey) && modifiers.shiftKey)
	{
		// Ctrl+Shift+click: next type, Ctrl+Alt+Shift+click: previous type
		changeLayoutItemType(item.id, !modifiers.altKey);
		return;
	}
	if (modifiers.ctrlKey || modifiers.metaKey)
	{
		toggleLayoutSelection(item);
		return;
	}
	if (modifiers.shiftKey)
	{
		rotateObject(item.id);
		return;
	}
}, true);

// order of deletion: items that may depend on tracks (e.g. signals, feedbacks) are deleted before the tracks
var layoutDeleteOrder = ['r', 'si', 'f', 'sw', 'a', 'tx', 'c', 't'];

function isEditableElement(element)
{
	if (!element)
	{
		return false;
	}
	var tagName = element.tagName;
	return ((tagName === 'INPUT') || (tagName === 'TEXTAREA') || (tagName === 'SELECT') || element.isContentEditable);
}

function deleteLayoutSelection()
{
	if ((layoutSelection.size === 0) || (!isRealLayer()))
	{
		return;
	}
	cancelLayoutSelectRect();
	cancelLayoutDrag();
	hideAllContextMenus();
	var ids = Array.from(layoutSelection).filter(function(id) {
		return (layoutDeleteOrder.indexOf(id.split('_')[0]) >= 0);
	});
	ids.sort(function(a, b) {
		return layoutDeleteOrder.indexOf(a.split('_')[0]) - layoutDeleteOrder.indexOf(b.split('_')[0]);
	});
	deleteLayoutItems(ids, 0);
}

// deletes the layout items sequentially, so that dependencies are resolved in the correct order
function deleteLayoutItems(ids, index)
{
	if (index >= ids.length)
	{
		return;
	}
	var id = ids[index];
	var object = parseObjectIdentifier(id);
	var url = '/?cmd=' + object.split('=')[0] + 'delete&' + object;
	var xmlHttp = new XMLHttpRequest();
	xmlHttp.onreadystatechange = function() {
		if (xmlHttp.readyState !== 4)
		{
			return;
		}
		var response = xmlHttp.responseText;
		if (xmlHttp.status === 200)
		{
			if (response[21] === 'i')
			{
				layoutSelection.delete(id);
			}
			addInfoBox(response[21], response.substring(22, response.length - 7));
		}
		deleteLayoutItems(ids, index + 1);
	}
	xmlHttp.open('GET', url, true);
	xmlHttp.send(null);
}

document.addEventListener('keydown', function(event) {
	var deleteKey = ((event.key === 'Delete') || (event.metaKey && (event.key === 'Backspace')));
	if (deleteKey && (event.ctrlKey || event.metaKey) && (!event.shiftKey) && (!event.altKey))
	{
		if ((layoutSelection.size === 0) || isEditableElement(document.activeElement))
		{
			return;
		}
		event.preventDefault();
		deleteLayoutSelection();
		return;
	}
	if (event.key !== 'Escape')
	{
		return;
	}
	if (layoutSelectRect && layoutSelectRect.active && (!layoutSelectRect.cancelled))
	{
		cancelLayoutSelectRect(true);
		return;
	}
	if (layoutDrag && layoutDrag.moving && (!layoutDrag.cancelled))
	{
		cancelLayoutDrag(true);
		return;
	}
	clearLayoutSelection();
});

function parseObjectIdentifier(identifier)
{
	var dataArray = identifier.split('_');
	var type;
	switch(dataArray[0])
	{
		case "t":
			type = "track";
			break;

		case "sw":
			type = "switch";
			break;

		case "si":
			type = "signal";
			break;

		case "f":
			type = "feedback";
			break;

		case "a":
			type = "accessory";
			break;

		case "r":
			type = "route";
			break;

		case "tx":
			type = "text";
			break;

		case "c":
			type = "counter";
			break;

		default:
			type = "object";
			break;
	}
	return type + "=" + dataArray[1];
}

function showMenuConfig()
{
	var menuConfig = document.getElementById('menu_config');
	if (!menuConfig)
	{
		return;
	}

	if (menuConfig.classList.contains('menu_config'))
	{
		menuConfig.classList.replace('menu_config', 'menu_config_visible');
	}
	else
	{
		menuConfig.classList.replace('menu_config_visible', 'menu_config');
	}
}

function activateFullScreen()
{
	var element = document.documentElement;
	if (element.requestFullscreen)
	{
		element.requestFullscreen();
	}
}

function closeFullScreen()
{
	if (document.exitFullscreen)
	{
		document.exitFullscreen();
	}
}

function fullScreen()
{
	if (document.fullscreen)
	{
		closeFullScreen();
	}
	else
	{
		activateFullScreen();
	}
}

function onChangeLocoFunctionType(nr)
{
	var locoFunctionType = document.getElementById('s_f' + nr + '_type');
	if (!locoFunctionType)
	{
		return false;
	}
	var locoFunctionIcon = document.getElementById('s_f' + nr + '_icon_container');
	if (!locoFunctionIcon)
	{
		return false;
	}
	var locoFunctionTimer = document.getElementById('d_f' + nr + '_timer');
	if (!locoFunctionTimer)
	{
		return false;
	}
	var type = locoFunctionType.value;
	if (type == 0) // LocoFunctionTypeNone
	{
		locoFunctionIcon.classList.add('hidden');
	}
	else
	{
		locoFunctionIcon.classList.remove('hidden');
	}
	if (type == 4) // LocoFunctionTypeTimer
	{
		locoFunctionTimer.classList.remove('hidden');
	}
	else
	{
		locoFunctionTimer.classList.add('hidden');
	}
	return false;
}

function onClickAddresses(signal)
{
	var addressElement = document.getElementById('address');
	if (!addressElement)
	{
		return false;
	}
	var address = addressElement.value;

	var typeElement = document.getElementById('s_signaltype');
	if (!typeElement)
	{
		return false;
	}
	var type = typeElement.value;

	var url = '?cmd=signaladdresses&address=' + address + '&type=' + type + '&signal=' + signal;

	requestUpdateItem('addresses', url);
}

function onClickProgramRead()
{
	var controlElement = document.getElementById('s_controlraw');
	if (!controlElement)
	{
		return false;
	}
	var control = controlElement.value;

	var modeElement = document.getElementById('s_moderaw');
	if (!modeElement)
	{
		return false;
	}
	var mode = modeElement.value;

	var addressElement = document.getElementById('addressraw');
	if (!addressElement)
	{
		return false;
	}
	var address = addressElement.value;

	var indexElement = document.getElementById('indexraw');
	if (!indexElement)
	{
		return false;
	}
	var index = indexElement.value;

	var cvElement = document.getElementById('cvraw');
	if (!cvElement)
	{
		return false;
	}
	var cv = parseInt(cvElement.value) + (parseInt(index) * 1024);

	var valueElement = document.getElementById('valueraw');
	if (!valueElement)
	{
		return false;
	}
	valueElement.value = '-';
	update_valueraw();

	var url = '?cmd=programread&control=' + control + '&mode=' + mode + '&address=' + address + '&cv=' + cv;
	fireRequestAndForget(url);
	return false;
}

function onClickProgramReadMfx()
{
	var controlElement = document.getElementById('s_controlmfx');
	if (!controlElement)
	{
		return false;
	}
	var control = controlElement.value;

	var addressElement = document.getElementById('addressmfxraw');
	if (!addressElement)
	{
		return false;
	}
	var address = addressElement.value;

	var url = '?cmd=programreadmfx&control=' + control + '&addressmfx=' + address;
	fireRequestAndForget(url);
	return false;
}

function onClickProgramWrite()
{
	var controlElement = document.getElementById('s_controlraw');
	if (!controlElement)
	{
		return false;
	}
	var control = controlElement.value;

	var modeElement = document.getElementById('s_moderaw');
	if (!modeElement)
	{
		return false;
	}
	var mode = modeElement.value;

	var addressElement = document.getElementById('addressraw');
	if (!addressElement)
	{
		return false;
	}
	var address = addressElement.value;

	var indexElement = document.getElementById('indexraw');
	if (!indexElement)
	{
		return false;
	}
	var index = indexElement.value;

	var cvElement = document.getElementById('cvraw');
	if (!cvElement)
	{
		return false;
	}
	var cv = parseInt(cvElement.value) + (parseInt(index) * 1024);

	var valueElement = document.getElementById('valueraw');
	if (!valueElement)
	{
		return false;
	}
	var value = valueElement.value;
	var url = '?cmd=programwrite&control=' + control + '&mode=' + mode + '&address=' + address + '&cv=' + cv + '&value=' + value;
	fireRequestAndForget(url);
	return false;
}

function loadProgramModeSelector()
{
	var selectControl = document.getElementById('s_controlraw');
	if (!selectControl)
	{
		return;
	}
	var control = selectControl.value;

	var modeElement = document.getElementById('s_moderaw');
	if (!modeElement)
	{
		return false;
	}
	var mode = modeElement.value;

	var elementName = 'program_mode_selector';
	var url = '/?cmd=programmodeselector';
	url += '&control=' + control;
	url += '&mode=' + mode;
	requestUpdateItem(elementName, url);
}

function onChangeProgramModeSelector()
{
	var selectControl = document.getElementById('s_controlraw');
	if (!selectControl)
	{
		return;
	}
	var control = selectControl.value;

	var modeElement = document.getElementById('s_moderaw');
	if (!modeElement)
	{
		return false;
	}
	var mode = modeElement.value;

	var elementName = 'cv_fields';
	var url = '/?cmd=getcvfields';
	url += '&control=' + control;
	url += '&mode=' + mode;
	requestUpdateItem(elementName, url);
}

function updateName()
{
	var nameField = document.getElementById('name');
	if (!nameField)
	{
		return false;
	}
	var title = document.getElementById('popup_title');
	if (!title)
	{
		return false;
	}
	if (nameField.value.length > 0)
	{
		title.innerHTML = nameField.value;
	}
	else
	{
		title.innerHTML = 'NN';
	}
	return true;
}

function update_pin()
{
	let pinField = document.getElementById('pin');
	if (!pinField)
	{
		return false;
	}
	let pin = pinField.value;
	let calc_moduleField = document.getElementById('calc_module');
	if (!calc_moduleField)
	{
		return false;
	}
	calc_moduleField.innerHTML = ((pin - 1) >> 4) + 1;
	let calc_pinField = document.getElementById('calc_pin');
	if (!calc_pinField)
	{
		return false;
	}
	calc_pinField.innerHTML = ((pin - 1) & 0x0F) + 1;
	return false;
}

function getArgumentsOfHardwareType()
{
	var hardwareType = document.getElementById('s_hardwaretype');
	if (!hardwareType)
	{
		return false;
	}
	var url = '?cmd=controlarguments&hardwaretype=' + hardwareType.value;
	requestUpdateItem('controlarguments', url);
	return false;
}

function updateFeedbacksOfTrack()
{
	var track = document.getElementById('s_totrack');
	if (!track)
	{
		return false;
	}
	var url = '?cmd=feedbacksoftrack&track=' + track.value;
	requestUpdateItem('feedbacks', url);
	return false;
}

function addSlave(prefix)
{
	var counter = document.getElementById(prefix + 'counter');
	if (!counter)
	{
		return false;
	}
	var div = document.getElementById(prefix + 's');
	if (!div)
	{
		return false;
	}

	counter.value++;
	var url = '/?cmd=slaveadd&priority=' + counter.value + '&prefix=' + prefix;
	requestAddItem(prefix + '_new_' + counter.value, url);
	return false;
}

function addRelation(type)
{
	var relationCounter = document.getElementById('relationcounter' + type);
	if (!relationCounter)
	{
		return false;
	}
	var relationDiv = document.getElementById('relation' + type);
	if (!relationDiv)
	{
		return false;
	}

	var url = '/?cmd=relationadd&priority=' + relationCounter.value + '&type=' + type;
	requestAddItem('new_' + type + '_priority_' + relationCounter.value, url);
	relationCounter.value++;
	return false;
}

function addFeedback()
{
	var feedbackCounter = document.getElementById('feedbackcounter');
	if (!feedbackCounter)
	{
		return false;
	}

	var identifier = '';
	var track = document.getElementById('track');
	if (track)
	{
		identifier = '&track=' + track.value;
	}
	else
	{
		var signal = document.getElementById('signal');
		if (signal)
		{
			identifier = '&signal=' + signal.value;
		}
	}

	if (identifier.length == 0)
	{
		return false;
	}

	feedbackCounter.value++;
	var url = '/?cmd=feedbackadd&counter=' + feedbackCounter.value + identifier;
	requestUpdateItem('div_feedback_' + feedbackCounter.value, url);
	return false;
}

function execFunctionByName(name)
{
	if (typeof window[name] !== 'function')
	{
		return;
	}

	window[name]();
}

function checkIntegerValue(name, min, max)
{
	if (min > max)
	{
		return;
	}
	var input = document.getElementById(name);
	if (!input)
	{
		return;
	}

	if (isNaN(input.value) || (input.value < min))
	{
		input.value = min;
	}
	else if (input.value > max)
	{
		input.value = max;
	}

	execFunctionByName('update_' + name);
}

function isValidIp(value)
{
	var parts = value.split('.');
	if (parts.length != 4)
	{
		return false;
	}
	for (var i = 0; i < 4; ++i)
	{
		var part = parts[i];
		if ((part.length == 0) || (part.length > 3) || !/^[0-9]+$/.test(part))
		{
			return false;
		}
		if ((part.length > 1) && (part[0] == '0'))
		{
			return false;
		}
		if (parseInt(part, 10) > 255)
		{
			return false;
		}
	}
	return true;
}

function isIpInputValid(input)
{
	// values already stored in the database are accepted as long as they are not changed
	if (input.value == input.defaultValue)
	{
		return true;
	}
	return isValidIp(input.value);
}

function checkIpValue(name)
{
	var input = document.getElementById(name);
	if (!input)
	{
		return;
	}

	var filtered = input.value.replace(/[^0-9.]/g, '');
	if (filtered != input.value)
	{
		input.value = filtered;
	}

	if (isIpInputValid(input))
	{
		input.classList.remove('ip_invalid');
	}
	else
	{
		input.classList.add('ip_invalid');
	}
}

function checkIpInputsOfForm(form)
{
	var inputs = form.getElementsByClassName('ip');
	for (var i = 0; i < inputs.length; ++i)
	{
		var input = inputs[i];
		if (isIpInputValid(input))
		{
			continue;
		}
		input.classList.add('ip_invalid');
		input.focus();
		return false;
	}
	return true;
}

function incrementIntegerValue(name, max)
{
	var input = document.getElementById(name);
	if (!input)
	{
		return;
	}
	var value = parseInt(input.value) + 1;
	if (value > max)
	{
		return;
	}
	input.value = value;

	execFunctionByName('update_' + name);
}

function decrementIntegerValue(name, min)
{
	var input = document.getElementById(name);
	if (!input)
	{
		return;
	}
	var value = parseInt(input.value) - 1;
	if (value < min)
	{
		return;
	}
	input.value = value;

	execFunctionByName('update_' + name);
}

function updateDelayValue(name, value)
{
	var input = document.getElementById(name + '_value');
	var display = document.getElementById(name);
	if (!input || !display)
	{
		return;
	}

	input.value = value;
	display.value = (value / 10).toFixed(1);

	execFunctionByName('update_' + name);
}

function checkDelayValue(name, min, max)
{
	if (min > max)
	{
		return;
	}
	var display = document.getElementById(name);
	if (!display)
	{
		return;
	}

	var value = Math.round(parseFloat(display.value) * 10);
	if (isNaN(value) || value < min)
	{
		value = min;
	}
	else if (value > max)
	{
		value = max;
	}

	updateDelayValue(name, value);
}

function incrementDelayValue(name, max)
{
	var input = document.getElementById(name + '_value');
	if (!input)
	{
		return;
	}
	var value = parseInt(input.value) + 1;
	if (value > max)
	{
		return;
	}

	updateDelayValue(name, value);
}

function decrementDelayValue(name, min)
{
	var input = document.getElementById(name + '_value');
	if (!input)
	{
		return;
	}
	var value = parseInt(input.value) - 1;
	if (value < min)
	{
		return;
	}

	updateDelayValue(name, value);
}

function updateProgramHex(name)
{
	var raw = document.getElementById(name + 'raw');
	var hex = document.getElementById(name + 'hex');
	if (!raw || !hex)
	{
		return;
	}
	var value = Number(raw.value);
	hex.value = raw.value !== '' && Number.isInteger(value) && value >= 0 ? '0x' + value.toString(16).toUpperCase().padStart(2, '0') : '';
}

function update_addressraw()
{
	updateProgramHex('address');
}

function update_addressmfxraw()
{
	updateProgramHex('addressmfx');
}

function update_cvraw()
{
	updateProgramHex('cv');
}

function update_indexraw()
{
	updateProgramHex('index');
}

function update_valueraw()
{
	var element = document.getElementById('valueraw');
	if (!element)
	{
		return;
	}
	updateProgramHex('value');
	for (var bit = 0; bit < 8; ++bit)
	{
		updateCvBit(bit, (element.value >> bit) & 0x01);
	}
}

function updateCvBit(bit, value)
{
	var name = 'valueraw' + bit;
	var element = document.getElementById(name);
	if (!element)
	{
		return;
	}
	element.checked = value ? true : false;
}

function updateCvValue()
{
	var value = 0;
	for (var bit = 0; bit < 8; ++bit)
	{
		var element = document.getElementById('valueraw' + bit);
		if (!element)
		{
			return;
		}
		value |= (element.checked ? (1 << bit) : 0);
	}
	var element = document.getElementById('valueraw');
	if (!element)
	{
		return;
	}
	element.value = value;
	update_valueraw();
}

function setToggleButton(elementName, on)
{
	var elements = document.getElementsByName(elementName);
	for (var i = 0; i < elements.length; ++i)
	{
		if (on == 'true')
		{
			elements[i].classList.remove('button_off');
			elements[i].classList.add('button_on');
		}
		else
		{
			elements[i].classList.remove('button_on');
			elements[i].classList.add('button_off');
		}
	}
}

function deleteElement(elementName)
{
	var element = document.getElementById(elementName);
	if (element)
	{
		element.parentNode.removeChild(element);
	}
}

function onClickAccessory(accessoryID)
{
	var identifier = 'a_' + accessoryID;
	if (modifierKeyPressed(event))
	{
		rotateObject(identifier);
		return;
	}
	var element = document.getElementById(identifier);
	var url = '/?cmd=accessorystate';
	url += '&state=' + (element.classList.contains('accessory_off') ? 'on' : 'off');
	url += '&accessory=' + accessoryID;
	fireRequestAndForget(url);
	return false;
}

function onPointerDownAccessory(accessoryID)
{
	var identifier = 'a_' + accessoryID;
	if (modifierKeyPressed(event))
	{
		return;
	}
	if (event.button != 0)
	{
		return;
	}
	var element = document.getElementById(identifier);
	var url = '/?cmd=accessorystate';
	url += '&state=on';
	url += '&accessory=' + accessoryID;
	fireRequestAndForget(url);
	return false;
}

function onPointerUpAccessory(accessoryID)
{
	var identifier = 'a_' + accessoryID;
	if (modifierKeyPressed(event))
	{
		rotateObject(identifier);
		return;
	}
	if (event.button != 0)
	{
		return;
	}
	var element = document.getElementById(identifier);
	var url = '/?cmd=accessorystate';
	url += '&state=off';
	url += '&accessory=' + accessoryID;
	fireRequestAndForget(url);
	return false;
}

function onClickRoute(routeID)
{
	var element = document.getElementById('r_' + routeID);
	var url = '/?cmd=routeexecute';
	url += '&route=' + routeID;
	fireRequestAndForget(url);
	return false;
}

function onClickSwitch(event, switchID)
{
	var identifier = 'sw_' + switchID;
	if (modifierKeyPressed(event))
	{
		rotateObject(identifier);
		return;
	}
	var element = document.getElementById(identifier);
	var url = '/?cmd=switchstate&state='
	if (element.classList.contains('switch_straight'))
	{
		url += 'turnout'
	}
	else
	{
		url += 'straight'
	}
	url += '&switch=' + switchID;
	fireRequestAndForget(url);
	return false;
}

function onClickFeedback(feedbackID)
{
	var identifier = 'f_' + feedbackID;
	if (modifierKeyPressed(event))
	{
		rotateObject(identifier);
		return;
	}
	var element = document.getElementById(identifier);
	var url = '/?cmd=feedbackstate';
	url += '&state=' + (element.classList.contains('feedback_free') ? 'occupied' : 'free');
	url += '&feedback=' + feedbackID;
	fireRequestAndForget(url);
	return false;
}

function onClickSignal(signalID)
{
	var identifier = 'si_' + signalID;
	if (modifierKeyPressed(event))
	{
		rotateObject(identifier);
		return;
	}
	var element = document.getElementById(identifier);
	var url = '/?cmd=signalstate';
	url += '&state=' + (element.classList.contains('signal_clear') ? 'stop' : 'clear');
	url += '&signal=' + signalID;
	fireRequestAndForget(url);
	return false;
}

function onClickCounter(counterID)
{
	var identifier = 'c_' + counterID;
	if (modifierKeyPressed(event))
	{
		rotateObject(identifier);
		return;
	}
	return false;
}

function showMenu(elementName) {
	var element = document.getElementById(elementName);
	if (!element)
	{
		return;
	}

	var mouseX = event.clientX;
	var mouseY = event.clientY;
	var windowX = window.innerWidth;
	var windowY = window.innerHeight;

	if (windowX > (mouseX * 2)) {
		element.style.left = mouseX + "px";
		element.style.right = "auto";
	}
	else {
		element.style.left = "auto";
		element.style.right = (windowX - mouseX) + "px";
	}

	if (windowY > (mouseY * 2)) {
		element.style.top = mouseY + "px";
		element.style.bottom = "auto";
	}
	else {
		element.style.top = "auto";
		element.style.bottom = (windowY - mouseY) + "px";
	}
	element.style.display = 'block';
}

function showOnClickMenu(event, ID)
{
	if (modifierKeyPressed(event))
	{
		return true;
	}
	event.stopPropagation();
	hideAllContextMenus();
	showMenu(ID + '_onclick');
	return false;
}

function showContextMenu(event, ID)
{
	if (modifierKeyPressed(event))
	{
		return true;
	}
	event.stopPropagation();
	hideAllContextMenus();
	showMenu(ID + '_context');
	return false;
}

function onChangeCheckboxShowHide(checkboxId, divId, tabId)
{
	var checkbox = document.getElementById(checkboxId);
	if (!checkbox)
	{
		return;
	}
	var div = document.getElementById(divId);
	if (!div)
	{
		return;
	}
	div.hidden = !checkbox.checked;

	var tab = document.getElementById(tabId);
	if (!tab)
	{
		return;
	}
	if (checkbox.checked)
	{
		tab.classList.remove("hidden");
	}
	else
	{
		tab.classList.add("hidden");
	}
}

function onChangeTrackTypeMainTrack()
{
	let feedbacks = document.getElementById('tab_button_feedbacks');
	if (!feedbacks)
	{
		return;
	}
	let signals = document.getElementById('tab_button_signals');
	if (!signals)
	{
		return;
	}
	let automode = document.getElementById('tab_button_automode');
	if (!automode)
	{
		return;
	}
	let trackType = document.getElementById('s_tracktype');
	if (!trackType)
	{
		return;
	}
	let main = document.getElementById('s_main');
	if (!main)
	{
		return;
	}
	let name = document.getElementById('i_name');
	if (!name)
	{
		return;
	}
	let showname = document.getElementById('i_showname');
	if (!showname)
	{
		return;
	}
	let shownamecb = document.getElementById('showname');
	if (!shownamecb)
	{
		return;
	}
	let displayname = document.getElementById('i_displayname');
	if (!displayname)
	{
		return;
	}
	let length = document.getElementById('i_length');
	if (!length)
	{
		return;
	}

	if (main.value != 0)
	{
		feedbacks.classList.add('hidden');
		signals.classList.add('hidden');
		automode.classList.add('hidden');
		name.classList.add('hidden');
	}
	else
	{
		feedbacks.classList.remove('hidden');
		signals.classList.remove('hidden');
		automode.classList.remove('hidden');
		name.classList.remove('hidden');
	}

	let trackTypeValue = trackType.value;
	if ((trackTypeValue != 0) && (main.value != 0))
	{
		showname.classList.add('hidden');
	}
	else
	{
		showname.classList.remove('hidden');
	}

	if ((main.value != 0) || (trackTypeValue != 0) || (shownamecb.checked == false))
	{
		displayname.classList.add('hidden');
	}
	else
	{
		displayname.classList.remove('hidden');
	}

	if (trackTypeValue == 1 || trackTypeValue == 5 || trackTypeValue == 7 || trackTypeValue == 8 || trackTypeValue == 9)
	{
		length.classList.add('hidden');
	}
	else
	{
		length.classList.remove('hidden');
	}
}

function updateLayoutItem(elementName, data)
{
	var parentElement = document.getElementById('layout');
	if (parentElement)
	{
		deleteElement(elementName);
		var elementOnClickName = elementName + '_onclick';
		deleteElement(elementOnClickName);
		var elementContextName = elementName + '_context';
		deleteElement(elementContextName);
		parentElement.innerHTML += data;
		var i;
		var tags = document.getElementsByClassName('layout_item');
		for (i = 0; i < tags.length; i++)
		{
			var tag = tags[i];
			var clone = tag.cloneNode(true);
			tag.parentNode.replaceChild(clone, tag);
		}
		// the server sends the item without selection, so restore it
		applyLayoutSelection();
	}
}

function requestUpdateLayoutItem(elementName, url)
{
	var xmlHttp = new XMLHttpRequest();
	xmlHttp.onreadystatechange = function() {
		if (xmlHttp.readyState == 4 && xmlHttp.status == 200)
		{
			updateLayoutItem(elementName, xmlHttp.responseText);
		}
	}
	xmlHttp.open('GET', url, true);
	xmlHttp.send(null);
}

function addItem(elementName, data)
{
	var element = document.getElementById(elementName);
	if (!element)
	{
		return;
	}
	element.innerHTML += data;
}

function requestAddItem(elementName, url)
{
	var xmlHttp = new XMLHttpRequest();
	xmlHttp.onreadystatechange = function() {
		if (xmlHttp.readyState == 4 && xmlHttp.status == 200)
		{
			addItem(elementName, xmlHttp.responseText);
		}
	}
	xmlHttp.open('GET', url, true);
	xmlHttp.send(null);
}

function updateItem(elementName, data)
{
	var element = document.getElementById(elementName);
	if (!element)
	{
		return;
	}
	element.innerHTML = data;
}

function requestUpdateItem(elementName, url, followUpFunction)
{
	updateItem(elementName, "Loading...");
	var xmlHttp = new XMLHttpRequest();
	xmlHttp.onreadystatechange = function() {
		if (xmlHttp.readyState != 4 || xmlHttp.status != 200)
		{
			return;
		}
		updateItem(elementName, xmlHttp.responseText);
		if (followUpFunction === undefined)
		{
			return;
		}
		followUpFunction();
	}
	xmlHttp.open('GET', url, true);
	xmlHttp.send(null);
}

function updateTitle()
{
	var locoName = document.getElementById("loconame");
	if (!locoName)
	{
		return;
	}
	updateItem("title", locoName.innerHTML + " - RailControl");
}

function updateText(argumentMap)
{
	var layer = argumentMap.get('layer');
	var layerSelected = document.getElementById('s_layer').value;
	if (layer != layerSelected)
	{
		return;
	}

	var textID = argumentMap.get('text');
	elementName = 'tx_' + textID;
	var url = '/?cmd=textget';
	url += '&text=' + textID;
	requestUpdateLayoutItem(elementName, url);
}

function updateTrack(argumentMap)
{
	var layer = argumentMap.get('layer');
	var layerSelected = document.getElementById('s_layer').value;
	if (layer != layerSelected)
	{
		return;
	}

	var trackID = argumentMap.get('track');
	elementName = 't_' + trackID;
	var url = '/?cmd=trackget';
	url += '&track=' + trackID;
	requestUpdateLayoutItem(elementName, url);
}

function updateTrackState(argumentMap)
{
	var trackID = argumentMap.get('track');
	var signalID = argumentMap.get('signal');
	if (trackID > 0)
	{
		elementName = 't_' + trackID;
	}
	else if (signalID > 0)
	{
		elementName = 'si_' + signalID;
	}
	var element = document.getElementById(elementName);
	if (element)
	{
		var reserved = false;
		var occupied = false;
		var blocked = false;
		var error = false;
		var orientation = true;

		if (argumentMap.has('occupied'))
		{
			occupied = argumentMap.get('occupied') == 'true';
		}

		if (argumentMap.has('reserved'))
		{
			reserved = argumentMap.get('reserved') == 'true';
		}

		if (argumentMap.has('blocked'))
		{
			blocked = argumentMap.get('blocked') == 'true';
		}

		element.classList.remove('track_free');
		element.classList.remove('track_reserved');
		element.classList.remove('track_reserved_occupied');
		element.classList.remove('track_occupied');
		element.classList.remove('track_error');
		element.classList.remove('track_blocked');

		if (reserved && occupied)
		{
			element.classList.add('track_reserved_occupied');
		}
		else if (reserved)
		{
			element.classList.add('track_reserved');
		}
		else if (occupied)
		{
			element.classList.add('track_occupied');
		}
		else if (blocked)
		{
			element.classList.add('track_blocked');
		}
		else
		{
			element.classList.add('track_free');
		}

		if (error)
		{
			element.classList.add('track_error');
		}

		if (argumentMap.has('orientation'))
		{
			orientation = argumentMap.get('orientation') == 'true';
		}

		if (reserved)
		{
			element.classList.remove('loco_unknown');
			element.classList.add('loco_known');
		}
		else
		{
			element.classList.remove('loco_known');
			element.classList.add('loco_unknown');
		}
	}

	var onClickElement = document.getElementById(elementName + '_onclick');
	if (onClickElement)
	{
		if (reserved)
		{
			onClickElement.classList.remove('loco_unknown');
			onClickElement.classList.add('loco_known');
		}
		else
		{
			onClickElement.classList.remove('loco_known');
			onClickElement.classList.add('loco_unknown');
		}

		if (blocked)
		{
			onClickElement.classList.remove('track_unblocked');
			onClickElement.classList.add('track_blocked');
		}
		else
		{
			onClickElement.classList.remove('track_blocked');
			onClickElement.classList.add('track_unblocked');
		}

		if (orientation)
		{
			onClickElement.classList.remove('orientation_left');
			onClickElement.classList.add('orientation_right');
		}
		else
		{
			onClickElement.classList.remove('orientation_right');
			onClickElement.classList.add('orientation_left');
		}
	}

	if (argumentMap.has('loconame'))
	{
		let locoElement = document.getElementById(elementName + '_text_loconame');
		if (locoElement)
		{
			let orientationArrow = orientation ? '&rarr; ' : '&larr; ';
			let locoName = argumentMap.get('loconame');
			locoElement.innerHTML = orientationArrow + locoName;
		}
	}

	if (argumentMap.has('tooltip'))
	{
		let toolTip = document.getElementById(elementName + '_tooltip');
		if (toolTip)
		{
			toolTip.innerHTML = argumentMap.get('tooltip');
		}
	}
}

function updateAccessory(argumentMap)
{
	var layer = argumentMap.get('layer');
	var layerSelected = document.getElementById('s_layer').value;
	if (layer != layerSelected)
	{
		return;
	}

	var accessoryID = argumentMap.get('accessory');
	elementName = 'a_' + accessoryID;
	var url = '/?cmd=accessoryget';
	url += '&accessory=' + accessoryID;
	requestUpdateLayoutItem(elementName, url);
}

function updateSwitchState(argumentMap)
{
	if (!argumentMap.has('switch') || !argumentMap.has('state'))
	{
		return;
	}
	var elementName = 'sw_' + argumentMap.get('switch');
	var element = document.getElementById(elementName);
	if (!element)
	{
		return;
	}
	var state = argumentMap.get('state');
	updateSwitchStateDiv(element, state);
	elementName += '_onclick';
	element = document.getElementById(elementName);
	if (!element)
	{
		return;
	}
	updateSwitchStateDiv(element, state);
}

function updateSwitchStateDiv(element, state)
{
	element.classList.remove('switch_turnout');
	element.classList.remove('switch_straight');
	element.classList.remove('switch_third');
	switch (state)
	{
		case 'turnout':
			element.classList.add('switch_turnout');
			break;

		case 'straight':
			element.classList.add('switch_straight');
			break;

		case 'third':
			element.classList.add('switch_third');
			break;
	}
}

function updateSwitch(argumentMap)
{
	var layer = argumentMap.get('layer');
	var layerSelected = document.getElementById('s_layer').value;
	if (layer != layerSelected)
	{
		return;
	}

	var switchID = argumentMap.get('switch');
	elementName = 'sw_' + switchID;
	var url = '/?cmd=switchget';
	url += '&switch=' + switchID;
	requestUpdateLayoutItem(elementName, url);
}

function updateSignalState(argumentMap)
{
	if (!argumentMap.has('signal') || !argumentMap.has('state'))
	{
		return;
	}
	var elementName = 'si_' + argumentMap.get('signal');
	var element = document.getElementById(elementName);
	if (!element)
	{
		return;
	}
	var state = argumentMap.get('state');
	updateSignalStateDiv(element, state);
	elementName += '_onclick';
	element = document.getElementById(elementName);
	if (!element)
	{
		return;
	}
	updateSignalStateDiv(element, state);
}

function updateSignalStateDiv(element, state)
{
	element.classList.remove('signal_stop');
	element.classList.remove('signal_clear');
	element.classList.remove('signal_aspect2');
	element.classList.remove('signal_aspect3');
	element.classList.remove('signal_aspect4');
	element.classList.remove('signal_aspect5');
	element.classList.remove('signal_aspect6');
	element.classList.remove('signal_aspect7');
	element.classList.remove('signal_aspect8');
	element.classList.remove('signal_aspect9');
	element.classList.remove('signal_aspect10');
	element.classList.remove('signal_dark');
	element.classList.remove('signal_stopexpected');
	element.classList.remove('signal_clearexpected');
	element.classList.remove('signal_aspect2expected');
	element.classList.remove('signal_aspect3expected');
	element.classList.remove('signal_aspect4expected');
	element.classList.remove('signal_aspect5expected');
	element.classList.remove('signal_aspect6expected');
	element.classList.remove('signal_aspect7expected');
	element.classList.remove('signal_aspect8expected');
	element.classList.remove('signal_aspect9expected');
	element.classList.remove('signal_aspect10expected');
	switch (state)
	{
		case 'stop':
			element.classList.add('signal_stop');
			break;

		case 'clear':
			element.classList.add('signal_clear');
			break;

		case 'aspect2':
			element.classList.add('signal_aspect2');
			break;

		case 'aspect3':
			element.classList.add('signal_aspect3');
			break;

		case 'aspect4':
			element.classList.add('signal_aspect4');
			break;

		case 'aspect5':
			element.classList.add('signal_aspect5');
			break;

		case 'aspect6':
			element.classList.add('signal_aspect6');
			break;

		case 'aspect7':
			element.classList.add('signal_aspect7');
			break;

		case 'aspect8':
			element.classList.add('signal_aspect8');
			break;

		case 'aspect9':
			element.classList.add('signal_aspect9');
			break;

		case 'aspect10':
			element.classList.add('signal_aspect10');
			break;

		case 'dark':
			element.classList.add('signal_dark');
			break;

		case 'stopexpected':
			element.classList.add('signal_stopexpected');
			break;

		case 'clearexpected':
			element.classList.add('signal_clearexpected');
			break;

		case 'aspect2expected':
			element.classList.add('signal_aspect2expected');
			break;

		case 'aspect3expected':
			element.classList.add('signal_aspect3expected');
			break;

		case 'aspect4expected':
			element.classList.add('signal_aspect4expected');
			break;

		case 'aspect5expected':
			element.classList.add('signal_aspect5expected');
			break;

		case 'aspect6expected':
			element.classList.add('signal_aspect6expected');
			break;

		case 'aspect7expected':
			element.classList.add('signal_aspect7expected');
			break;

		case 'aspect8expected':
			element.classList.add('signal_aspect8expected');
			break;

		case 'aspect9expected':
			element.classList.add('signal_aspect9expected');
			break;

		case 'aspect10expected':
			element.classList.add('signal_aspect10expected');
			break;
	}
}

function updateSignal(argumentMap)
{
	var layer = argumentMap.get('layer');
	var layerSelected = document.getElementById('s_layer').value;
	if (layer != layerSelected)
	{
		return;
	}

	var signalID = argumentMap.get('signal');
	elementName = 'si_' + signalID;
	var url = '/?cmd=signalget';
	url += '&signal=' + signalID;
	requestUpdateLayoutItem(elementName, url);
}

function updateCounterState(argumentMap)
{
	if (!argumentMap.has('counter') || !argumentMap.has('count'))
	{
		return;
	}
	var elementName = 'c_' + argumentMap.get('counter');
	var element = document.getElementById(elementName);
	if (!element)
	{
		return;
	}
	var count = argumentMap.get('count');
	elementName += '_text';
	element = document.getElementById(elementName);
	if (!element)
	{
		return;
	}
	element.innerHTML = count;
}

function updateCounter(argumentMap)
{
	var layer = argumentMap.get('layer');
	var layerSelected = document.getElementById('s_layer').value;
	if (layer != layerSelected)
	{
		return;
	}

	var counterID = argumentMap.get('counter');
	elementName = 'c_' + counterID;
	var url = '/?cmd=counterget';
	url += '&counter=' + counterID;
	requestUpdateLayoutItem(elementName, url);
}

function updateFeedback(argumentMap)
{
	var layer = argumentMap.get('layer');
	var layerSelected = document.getElementById('s_layer').value;
	if (layer != layerSelected)
	{
		return;
	}

	var feedbackID = argumentMap.get('feedback');
	elementName = 'f_' + feedbackID;
	var url = '/?cmd=feedbackget';
	url += '&feedback=' + feedbackID;
	url += '&layer=' + layerSelected;
	requestUpdateLayoutItem(elementName, url);
	loadLayerSelector();
}

function dataUpdate(event)
{
	var status = document.getElementById('status');
	var arguments = event.data.split(';');
	var argumentMap = new Map();
	arguments.forEach(function(argument) {
		var parts = argument.split('=');
		if (parts[0] == 'status')
		{
			var statusData = status.innerHTML + parts[1] + '<br>';
			status.innerHTML = statusData.substring(statusData.length - 2500);
			status.scrollTop = status.scrollHeight - status.clientHeight;
		}
		argumentMap.set(parts[0], parts[1]);
	});

	var elementName = "";
	var command = argumentMap.get('command');
	if (command == 'warning')
	{
		var state = argumentMap.get('status');
		addInfoBox('w', state);
	}
	else if (command == 'error')
	{
		var state = argumentMap.get('status');
		addInfoBox('e', state);
	}
	else if (command == 'booster')
	{
		elementName = 'skip_booster';
		var on = argumentMap.get('on');
		setToggleButton(elementName, on);
	}
	else if (command == 'globalmute')
	{
		elementName = 'skip_globalmute';
		var on = argumentMap.get('on');
		setToggleButton(elementName, on);
	}
	else if (command == 'locospeed')
	{
		var speed = argumentMap.get('speed');
		elementName = 'locospeed_' + argumentMap.get('loco');
		var elements = document.getElementsByName(elementName);
		for (var i = 0; i < elements.length; ++i)
		{
			elements[i].value = speed;
		}
	}
	else if (command == 'locofunction')
	{
		elementName = 'skip_locofunction_' + argumentMap.get('loco') + '_' + argumentMap.get('function');
		var on = argumentMap.get('on');
		setToggleButton(elementName, on);
	}
	else if (command == 'locoorientation')
	{
		elementName = 'skip_locoorientation_' + argumentMap.get('loco');
		var on = argumentMap.get('orientation');
		setToggleButton(elementName, on);
	}
	else if (command == 'accessory')
	{
		elementName = 'a_' + argumentMap.get('accessory');
		var element = document.getElementById(elementName);
		if (element && argumentMap.has('state'))
		{
			var state = argumentMap.get('state');
			if (state == 'green')
			{
				element.classList.remove('accessory_off');
				element.classList.add('accessory_on');
			}
			else
			{
				element.classList.remove('accessory_on');
				element.classList.add('accessory_off');
			}
		}
	}
	else if (command == 'accessorysettings')
	{
		updateAccessory(argumentMap);
	}
	else if (command == 'accessorydelete')
	{
		elementName = 'a_' + argumentMap.get('accessory');
		deleteElement(elementName);
	}
	else if (command == 'switch')
	{
		updateSwitchState(argumentMap);
	}
	else if (command == 'switchsettings')
	{
		updateSwitch(argumentMap);
	}
	else if (command == 'switchdelete')
	{
		elementName = 'sw_' + argumentMap.get('switch');
		deleteElement(elementName);
		deleteElement(elementName + '_onclick');
		deleteElement(elementName + '_context');
	}
	else if (command == 'signal')
	{
		updateSignalState(argumentMap);
	}
	else if (command == 'signalsettings')
	{
		updateSignal(argumentMap);
	}
	else if (command == 'signaldelete')
	{
		elementName = 'si_' + argumentMap.get('signal');
		deleteElement(elementName);
		deleteElement(elementName + '_onclick');
		deleteElement(elementName + '_context');
	}
	else if (command == 'routesettings')
	{
		var routeID = argumentMap.get('route');
		elementName = 'r_' + routeID;
		var url = '/?cmd=routeget';
		url += '&route=' + routeID;
		requestUpdateLayoutItem(elementName, url);
	}
	else if (command == 'routedelete')
	{
		elementName = 'r_' + argumentMap.get('route');
		deleteElement(elementName);
		deleteElement(elementName + '_context');
	}
	else if (command == 'textsettings')
	{
		updateText(argumentMap);
	}
	else if (command == 'textdelete')
	{
		elementName = 'tx_' + argumentMap.get('text');
		deleteElement(elementName);
		deleteElement(elementName + '_context');
	}
	else if (command == 'countersettings')
	{
		updateCounter(argumentMap);
	}
	else if (command == 'counterdelete')
	{
		elementName = 'c_' + argumentMap.get('counter');
		deleteElement(elementName);
		deleteElement(elementName + '_context');
	}
	else if (command == 'counterstate')
	{
		updateCounterState(argumentMap);
	}
	else if (command == 'trackstate')
	{
		updateTrackState(argumentMap);
	}
	else if (command == 'tracksettings')
	{
		updateTrack(argumentMap);
	}
	else if (command == 'trackdelete')
	{
		elementName = 't_' + argumentMap.get('track');
		deleteElement(elementName);
		deleteElement(elementName + '_onclick');
		deleteElement(elementName + '_context');
	}
	else if (command == 'feedback')
	{
		elementName = 'f_' + argumentMap.get('feedback');
		var element = document.getElementById(elementName);
		if (element && argumentMap.has('state'))
		{
			var state = argumentMap.get('state');
			if (state == 'on')
			{
				element.classList.remove('feedback_free');
				element.classList.add('feedback_occupied');
			}
			else
			{
				element.classList.remove('feedback_occupied');
				element.classList.add('feedback_free');
			}
		}
	}
	else if (command == 'feedbacksettings')
	{
		updateFeedback(argumentMap);
	}
	else if (command == 'feedbackdelete')
	{
		elementName = 'f_' + argumentMap.get('feedback');
		deleteElement(elementName);
		deleteElement(elementName + '_context');
		loadLayerSelector();
	}
	else if ((command == 'locosettings')
		|| (command == 'locodelete')
		|| (command == 'multipleunitsettings')
		|| (command == 'multipleunitdelete'))
	{
		loadLocoSelectors();
	}
	else if ((command == 'layersettings')
		|| (command == 'layerdelete'))
	{
		loadLayerSelector();
	}
	else if (command == 'decoderdatamfx')
	{
		var addressElement = document.getElementById('addressmfxraw');
		if ((!addressElement)
			|| (parseInt(addressElement.value, 10) != parseInt(argumentMap.get('address'), 10)))
		{
			return;
		}

		var manufacturerElement = document.getElementById('manufacturermfx');
		if ((manufacturerElement) && (argumentMap.has('manufacturer')))
		{
			manufacturerElement.value = decodeURIComponent(argumentMap.get('manufacturer'));
		}

		var productElement = document.getElementById('productmfx');
		if ((productElement) && (argumentMap.has('product')))
		{
			productElement.value = parseInt(argumentMap.get('product'), 10);
		}

		var nameElement = document.getElementById('namemfx');
		if ((nameElement) && (argumentMap.has('name')))
		{
			nameElement.value = decodeURIComponent(argumentMap.get('name'));
		}
	}
	else if (command == 'cvvalue')
	{
		let cv = argumentMap.get('cv');
		let index = cv >> 10;
		cv &= 0x3FF;

		let cvElementName = 'cvraw';
		let cvElement = document.getElementById(cvElementName);
		if (cvElement)
		{
			cvElement.value = cv;
			updateProgramHex('cv');
		}

		let indexElementName = 'indexraw';
		let indexElement = document.getElementById(indexElementName);
		if (indexElement)
		{
			indexElement.value = index;
			updateProgramHex('index');
		}

		let value = argumentMap.get('value');
		let valueElementName = 'valueraw';
		let valueElement = document.getElementById(valueElementName);
		if (valueElement)
		{
			valueElement.value = value;
			update_valueraw();
		}
	}
}

function dataUpdateError()
{
	var body = document.getElementById("body");
	body.innerHTML = '<h1>RailControl shut down</h2><p>Please start RailControl server again.</p><hr><h1>RailControl wurde heruntergefahren</h1><p>Bitte starte den RailControl server wieder.</p><hr><h1>RailControl se ha apagado</h2><p>Por favor reinicie el servidor RailControl otra vez.</p>';
	checkAvailability();
}

function addUrlParameter(url, name, value)
{
	return url + (url.indexOf('?') == -1 ? '?' : '&') + name + '=' + encodeURIComponent(value);
}

function loadPopup(url, prevCmd)
{
	if (prevCmd != undefined && prevCmd != '')
	{
		url = addUrlParameter(url, 'prevcmd', prevCmd);
	}

	url += '&posx=' + window.layoutPosX;
	url += '&posy=' + window.layoutPosY;
	url += '&posz=' + document.getElementById('s_layer').value;
	var xmlHttp = new XMLHttpRequest();
	xmlHttp.onreadystatechange = function() {
		if (xmlHttp.readyState !== 4 || xmlHttp.status !== 200)
		{
			return;
		}
		var popup = document.getElementById('popup');
		popup.innerHTML = xmlHttp.responseText;
		if (prevCmd != undefined && prevCmd != '')
		{
			var form = document.getElementById('editform');
			if (form)
			{
				var input = document.createElement('input');
				input.type = 'hidden';
				input.name = 'prevcmd';
				input.value = prevCmd;
				form.appendChild(input);
			}
		}
		popup.style.display = 'block';
	}
	xmlHttp.open('GET', url, true);
	xmlHttp.send(null);
}

function loadLocoSelector(selector)
{
	var locoValue = document.getElementById('s_loco_' + selector).value;
	var url = '/?cmd=locoselector&selector=' + selector + '&loco=' + locoValue;
	var xmlHttp = new XMLHttpRequest();
	xmlHttp.onload = function()
	{
		if (xmlHttp.status !== 200)
		{
			return;
		}
		var element = document.getElementById('loco_selector_' + selector);
		element.innerHTML = xmlHttp.responseText;
		loadLoco(selector);
	}
	xmlHttp.open('GET', url, true);
	xmlHttp.send(null);
}

function loadLocoSelectors()
{
	for (var selector = 1; selector <= MaxNumberOfLocoControls; ++selector)
	{
		loadLocoSelector(selector);
	}
}

function loadLayerSelector()
{
	var layerValue = document.getElementById('s_layer').value;
	var url = '/?cmd=layerselector&layer=' + layerValue;
	var xmlHttp = new XMLHttpRequest();
	xmlHttp.onload = function()
	{
		if (xmlHttp.status !== 200)
		{
			return;
		}
		var element = document.getElementById('layer_selector');
		element.innerHTML = xmlHttp.responseText;
		loadLayout();
	}
	xmlHttp.open('GET', url, true);
	xmlHttp.send(null);
}

function loadProtocol(type, ID)
{
	var selectControl = document.getElementById('s_control');
	if (!selectControl)
	{
		return;
	}
	var controlID = selectControl.value;
	var elementName = 'select_protocol';
	var selectProtocol = document.getElementById(elementName);
	if (!selectProtocol)
	{
		return;
	}
	var url = '/?cmd=protocol';
	url += '&control=' + controlID;
	url += '&' + type + '=' + ID;
	var selectMatchKey = document.getElementById('s_matchkey');
	if (selectMatchKey)
	{
		url += '&matchkey=' + encodeURIComponent(selectMatchKey.value);
	}
	// the protocol may have changed, so the address has to be checked again
	requestUpdateItem(elementName, url, checkAddress);
}

function checkAddress()
{
	var form = document.getElementById('editform');
	if (form && form.elements['loco'])
	{
		checkLocoAddress();
		return;
	}
	checkAccessoryAddress();
}

function checkLocoAddress()
{
	if (!document.getElementById('address_used'))
	{
		return;
	}
	var form = document.getElementById('editform');
	if (!form)
	{
		return;
	}
	var elements = form.elements;
	if (!elements['control'] || !elements['address'] || !elements['loco'])
	{
		return;
	}
	var url = '/?cmd=checklocoaddress';
	url += '&control=' + encodeURIComponent(elements['control'].value);
	if (elements['protocol'])
	{
		url += '&protocol=' + encodeURIComponent(elements['protocol'].value);
	}
	url += '&address=' + encodeURIComponent(elements['address'].value);
	url += '&loco=' + encodeURIComponent(elements['loco'].value);
	requestAddressUsed(url);
}

// no "Loading..." while typing, the element address_used is only updated with the answer
function requestAddressUsed(url)
{
	var xmlHttp = new XMLHttpRequest();
	xmlHttp.onreadystatechange = function() {
		if (xmlHttp.readyState != 4 || xmlHttp.status != 200)
		{
			return;
		}
		updateItem('address_used', xmlHttp.responseText);
	}
	xmlHttp.open('GET', url, true);
	xmlHttp.send(null);
}

function checkAccessoryAddress()
{
	if (!document.getElementById('address_used'))
	{
		return;
	}
	var form = document.getElementById('editform');
	if (!form)
	{
		return;
	}
	var elements = form.elements;
	if (!elements['control'] || !elements['address'])
	{
		return;
	}
	var url = '/?cmd=checkaccessoryaddress';
	url += '&control=' + encodeURIComponent(elements['control'].value);
	if (elements['protocol'])
	{
		url += '&protocol=' + encodeURIComponent(elements['protocol'].value);
	}
	url += '&address=' + encodeURIComponent(elements['address'].value);
	if (elements['switch'])
	{
		url += '&switch=' + encodeURIComponent(elements['switch'].value);
		if (elements['type'])
		{
			url += '&type=' + encodeURIComponent(elements['type'].value);
		}
	}
	else if (elements['signal'])
	{
		url += '&signal=' + encodeURIComponent(elements['signal'].value);
		if (elements['signaltype'])
		{
			url += '&type=' + encodeURIComponent(elements['signaltype'].value);
		}
	}
	else if (elements['accessory'])
	{
		url += '&accessory=' + encodeURIComponent(elements['accessory'].value);
	}
	requestAddressUsed(url);
}

function loadQrCode()
{
	var urlElement = document.getElementById('s_defaultclienturl');
	if (!urlElement)
	{
		return;
	}
	var url = '/?cmd=qrcode';
	url += '&url=' + encodeURIComponent(urlElement.value);
	requestUpdateItem('qrcode', url);
}

function loadAccessoryAddress()
{
	var selectAccessoryType = document.getElementById('s_connectiontype');
	if (!selectAccessoryType)
	{
		return;
	}
	var type = selectAccessoryType.value;
	var elementName = 'select_address';
	var selectAddress = document.getElementById(elementName);
	if (!selectAddress)
	{
		return;
	}
	var intAddress = document.getElementById('address');
	if (!intAddress)
	{
		return;
	}
	var address = intAddress.value;
	var selectPort = document.getElementById('s_port');
	if (!selectPort)
	{
		selectPort = document.getElementById('port');
		if (!selectPort)
		{
			return;
		}
	}
	var port = selectPort.value;
	var url = '/?cmd=accessoryaddress';
	url += '&type=' + type;
	url += '&address=' + address;
	url += '&port=' + port;
	requestUpdateItem(elementName, url);
}

function loadDeviceBus()
{
	var selectControl = document.getElementById('s_control');
	if (!selectControl)
	{
		return;
	}
	var controlID = selectControl.value;
	var elementName = 'select_device_bus';
	var selectDeviceBus = document.getElementById(elementName);
	if (!selectDeviceBus)
	{
		return;
	}
	var intDevice = document.getElementById('device');
	if (!intDevice)
	{
		return;
	}
	var device = intDevice.value;
	var intBus = document.getElementById('bus');
	if (!intBus)
	{
		return;
	}
	var bus = intBus.value;
	var url = '/?cmd=devicebus';
	url += '&control=' + controlID;
	url += '&device=' + device;
	url += '&bus=' + bus;
	requestUpdateItem(elementName, url);
}

function loadRelationObject(atlock, priority, objectType = 0, id = 0, state = 0)
{
	var elementName = 'relation_' + atlock + '_' + priority;
	var object = document.getElementById(elementName);
	if (!object)
	{
		return;
	}
	if (objectType == 0)
	{
		var typeSelector = document.getElementById('s_' + elementName + '_type');
		if (!typeSelector)
		{
			return;
		}
		objectType = typeSelector.value;
	}
	var url = '/?cmd=relationobject';
	url += '&objecttype=' + objectType;
	url += '&priority=' + priority;
	url += '&atlock=' + atlock;
	if (objectType != 0)
	{
		url += '&id=' + id;
		url += '&state=' + state;
	}
	requestUpdateItem(elementName + "_object", url);
}

function loadRelationObjectStates(type, name)
{
	var elementName = name + '_state';
	var object = document.getElementById(elementName);
	if (!object)
	{
		return;
	}
	var object = document.getElementById('s_' + name + '_id');
	if (!object)
	{
		return;
	}
	var objectId = object.value;
	var url = '/?cmd=' + type + 'states';
	url += '&' + type + '=' + objectId;
	url += '&name=' + name;
	requestUpdateItem(elementName, url);
}

function loadLayoutContext(event)
{
	if (modifierKeyPressed(event))
	{
		return true;
	}
	event.preventDefault();
	hideAllContextMenus();
	showMenu('layout_context');
	var x = Math.round(event.target.scrollLeft + event.offsetX, 0);
	var y = Math.round(event.target.scrollTop + event.offsetY, 0);
	window.layoutPosX = Math.floor(x / 36);
	window.layoutPosY = Math.floor(y / 36);
	return true;
}

function isInLayout(position)
{
	layoutPosition = document.querySelector('.layout').getBoundingClientRect();
	return (position.pageX >= layoutPosition.left && position.pageX <= layoutPosition.right && position.pageY >= layoutPosition.top && position.pageY <= layoutPosition.bottom);
}

function hideAllContextMenus()
{
	var menus = document.getElementsByClassName('contextmenu');
	for (var i = 0; i < menus.length; ++i)
	{
		menus[i].style.display = 'none';
	}
}

function hideElement(name)
{
	var element = document.getElementById(name);
	if (!element)
	{
		return;
	}
	element.style.display = 'none';
}

function loadLoco(selector)
{
	var loco = document.getElementById('s_loco_' + selector);
	if (!loco)
	{
		return;
	}
	requestUpdateItem('loco_' + selector, '/?cmd=loco&loco=' + loco.value, updateTitle);
}

function loadLayout()
{
	var layer = document.getElementById('s_layer');
	if (layer)
	{
		cancelLayoutDrag();
		clearLayoutSelection();
		requestUpdateItem('layout', '/?cmd=layout&layer=' + layer.value);
		var context = document.getElementById('layout_context');
		if (layer.value > 0)
		{
			context.classList.remove('feedback_layer');
		}
		else
		{
			context.classList.add('feedback_layer');
		}
	}
}

function sendTimestamp()
{
	var url = '/?cmd=timestamp&timestamp=';
	var timestamp = Math.round(Date.now() / 1000);
	url += timestamp;
	fireRequestAndForget(url);
}

function startUp()
{
	let body = document.getElementById('body');
	if (body)
	{
		body.addEventListener('click', function(event) {
			if (event.button == 2)
			{
				return false;
			}
			hideAllContextMenus();
			return true;
		}, true);
		body.addEventListener('keydown', function(event) {
			if (document.body.classList.contains('rc-modern-ui'))
			{
				return true;
			}
			if (window.rcKeymap && window.rcKeymap.isCapturing())
			{
				return true;
			}
			if (typeof isEditableElement === 'function' && isEditableElement(document.activeElement))
			{
				return true;
			}
			let popup = document.getElementById('popup');
			if (popup)
			{
				let popupstyle = window.getComputedStyle(popup, null).display;
				if (popupstyle != 'none')
				{
					return true;
				}
			}
			let action = window.rcKeymap ? window.rcKeymap.matchAction(event) : null;
			if (!action)
			{
				if (event.key === '8') action = 'speedUp';
				else if (event.key === '2') action = 'speedDown';
				else if (event.key === '9') action = 'speedFastUp';
				else if (event.key === '3') action = 'speedFastDown';
				else if (event.keyCode == 45) action = 'speedStop';
				else if (event.key === '4') action = 'dirLeft';
				else if (event.key === '6') action = 'dirRight';
			}
			if (!action)
			{
				return true;
			}
			if (action === 'boosterToggle')
			{
				let booster_button = document.getElementById('skip_booster');
				if (!booster_button)
				{
					return true;
				}
				let on = !booster_button.classList.contains('button_on');
				fireRequestAndForget('/?cmd=booster&on=' + (on ? '1' : '0'));
				event.preventDefault();
				return false;
			}
			else if (action === 'globalMute')
			{
				let mute_button = document.getElementById('skip_globalmute');
				let on = mute_button ? !mute_button.classList.contains('button_on') : true;
				fireRequestAndForget('/?cmd=globalmute&on=' + (on ? '1' : '0'));
				event.preventDefault();
				return false;
			}
			else if (action === 'stopAll')
			{
				fireRequestAndForget('/?cmd=stopallimmediately');
				event.preventDefault();
				return false;
			}
			else if (action === 'speedUp')
			{
				locoSpeedChange(+8);
				event.preventDefault();
			}
			else if (action === 'speedDown')
			{
				locoSpeedChange(-8);
				event.preventDefault();
			}
			else if (action === 'speedFastUp')
			{
				locoSpeedChange(+80);
				event.preventDefault();
			}
			else if (action === 'speedFastDown')
			{
				locoSpeedChange(-80);
				event.preventDefault();
			}
			else if (action === 'speedStop')
			{
				locoSpeedChange(-1024);
				event.preventDefault();
			}
			else if (action === 'dirLeft')
			{
				locoOrientationChange(0);
				event.preventDefault();
			}
			else if (action === 'dirRight')
			{
				locoOrientationChange(1);
				event.preventDefault();
			}
			else if (action.indexOf('fn') === 0)
			{
				let fnNr = parseInt(action.substring(2), 10);
				if (!isNaN(fnNr))
				{
					locoFunctionToggle(fnNr);
					event.preventDefault();
				}
			}
		}, true);
	}
	updateLocoControls();
	loadLoco(1);
	loadLoco(2);
	loadLoco(3);
	loadLoco(4);
	loadLoco(5);
	loadLayout();
	sendTimestamp();
}

function ShowTab(tabName)
{
	var tabs = document.getElementsByClassName('tab_content');
	if (!tabs)
	{
		return;
	}

	for (var i = 0; i < tabs.length; ++i)
	{
		var tab = tabs[i];
		tab.classList.add('hidden');
	}

	var tab = document.getElementById('tab_' + tabName);
	if (!tab)
	{
		return;
	}
	tab.classList.remove('hidden');
	if (tabName === 'shortcuts' && window.rcKeymap)
	{
		window.rcKeymap.renderEditor(tab, { theme: 'legacy' });
	}

	var tabButtons = document.getElementsByClassName('tab_button');
	if (!tabButtons)
	{
		return;
	}

	for (var i = 0; i < tabButtons.length; ++i)
	{
		var tabButton = tabButtons[i];
		tabButton.classList.remove('tab_button_selected');
	}

	var tabButton = document.getElementById('tab_button_' + tabName);
	if (!tabButton)
	{
		return;
	}
	tabButton.classList.add('tab_button_selected');
}

function hidePopup()
{
	var popup = document.getElementById('popup');
	popup.style.display = 'none';
}

function cancelEditForm()
{
	var form = document.getElementById('editform');
	if (!form)
	{
		hidePopup();
		return;
	}
	var prevCmd = '';
	var i = 0;
	while (true)
	{
		var formElement = form[i];
		if (formElement == undefined)
		{
			break;
		}
		if (formElement.name == 'prevcmd')
		{
			prevCmd = formElement.value;
		}
		++i;
	}
	if (prevCmd != '')
	{
		loadPopup('/?cmd=' + prevCmd);
		return;
	}
	hidePopup();
}

var infoID = 0;

function addInfoBox(type, info)
{
	var id = 'res_' + ++infoID;

	var className;

	switch (type)
	{
		case 'i': // info
			hidePopup();
			className = 'infoboxinfo';
			setTimeout(function()
			{
				deleteElement(id);
			}, 2000);
			break;

		case 'w': // warning
			hidePopup();
			className = 'infoboxwarning';
			setTimeout(function()
			{
				deleteElement(id);
			}, 10000);
			break;

		case 'e': // error
			className = 'infoboxerror';
			break;

		default:
			className  = 'infoboxunknown';
	}

	var preparedInfo = '<div id="' + id + '" class="' + className + '" onClick="deleteElement(\'' + id + '\');">' + info + '</div>';
	var infobox = document.getElementById('infobox');
	infobox.innerHTML += preparedInfo;
}

function submitEditForm()
{
	var body = '';
	var form = document.getElementById('editform');
	if (!checkIpInputsOfForm(form))
	{
		return false;
	}
	var hasFileInput = false;
	var parameterCount = 0;
	var prevCmd = '';
	var i = 0;
	while (true)
	{
		var formElement = form[i];
		if (formElement == undefined)
		{
			break;
		}
		if (formElement.type == 'file')
		{
			hasFileInput = true;
		}
		if (formElement.name.substr(0, 5) == "skip_")
		{
			++i;
			continue;
		}
		if (formElement.name == 'prevcmd')
		{
			prevCmd = formElement.value;
		}
		if (parameterCount > 0)
		{
			body += '&';
		}
		body += encodeURIComponent(formElement.name);
		body += '=';
		if (formElement.type == 'checkbox')
		{
			body += encodeURIComponent(formElement.checked);
		}
		else
		{
			body += encodeURIComponent(formElement.value);
		}
		++parameterCount;
		++i;
	}
	var xmlHttp = new XMLHttpRequest();
	xmlHttp.onreadystatechange = function() {
		if (xmlHttp.readyState !== 4 || xmlHttp.status !== 200)
		{
			return;
		}
		var response = xmlHttp.responseText;
		addInfoBox(response[21], response.substring(22, response.length - 7));
		if (response[21] == 'i' && prevCmd != '')
		{
			loadPopup('/?cmd=' + prevCmd);
		}
		else if (response[21] == 'i')
		{
			hidePopup();
		}
	}
	xmlHttp.open('POST', '/', true);
	if (hasFileInput)
	{
		xmlHttp.send(new FormData(form));
	}
	else
	{
		xmlHttp.setRequestHeader('Content-Type', 'application/x-www-form-urlencoded');
		xmlHttp.send(body);
	}
	return false;
}

var updateSliderAllowed = true;
var locoSpeedPending = null;

function locoSpeedSliderOnInput(locoId)
{
	locoSpeedPending = locoId;
	if (!updateSliderAllowed)
	{
		return false;
	}

	setTimeout(function()
	{
		updateSliderAllowed = true;
		if (locoSpeedPending !== null)
		{
			var pending = locoSpeedPending;
			locoSpeedPending = null;
			locoSpeedSliderOnInput(pending);
		}
	}, 200);
	locoSpeedSliderOnChange(locoId);
	updateSliderAllowed = false;
	return false;
}

function locoSpeedSliderOnChange(locoId)
{
	var slider = document.getElementById('locospeed_' + locoId);
	if (!slider)
	{
		return false;
	}

	locoSpeedPending = null;
	var url = '/?cmd=locospeed&loco=';
	url += locoId;
	url += '&speed=';
	url += slider.value;
	fireRequestAndForget(url);
	updateSliderAllowed = true;
	return false;
}

function locoSpeedChange(delta)
{
	let loco = document.getElementById('loco');
	if (!loco)
	{
		return false;
	}
	let locoId = loco.value;
	let slider = document.getElementById('locospeed_' + locoId);
	if (!slider)
	{
		return false;
	}
	let oldValue = +slider.value;
	let newValue = 0 + oldValue;
	newValue += delta;
	if (newValue > 1023)
	{
		newValue = 1023;
	}
	if (newValue < 0)
	{
		newValue = 0;
	}
	let url = '/?cmd=locospeed&loco=';
	url += locoId;
	url += '&speed=';
	url += newValue;
	fireRequestAndForget(url);
	return false;
}

function locoOrientationChange(orientation)
{
	let loco = document.getElementById('loco');
	if (!loco)
	{
		return false;
	}
	let locoId = loco.value;
	let url = '/?cmd=locoorientation&loco=';
	url += locoId;
	url += '&on=';
	url += orientation;
	fireRequestAndForget(url);
	return false;
}

function locoFunctionToggle(fnNr)
{
	let loco = document.getElementById('loco');
	if (!loco || !loco.value)
	{
		return false;
	}
	let locoId = loco.value;
	let btn = document.getElementById('skip_locofunction_' + locoId + '_' + fnNr)
		|| document.getElementById('locofunction_' + locoId + '_' + fnNr)
		|| document.querySelector('[id$="locofunction_' + locoId + '_' + fnNr + '"]');
	if (btn)
	{
		btn.click();
		return true;
	}
	return false;
}

(function () {
	const STORAGE_KEY = 'rc_keybindings';
	const DEFAULTS = {
		globalMute: 'm',
		boosterToggle: ' ',
		stopAll: '',
		speedUp: 'ArrowUp',
		speedDown: 'ArrowDown',
		speedFastUp: 'PageUp',
		speedFastDown: 'PageDown',
		speedStop: '0',
		dirLeft: 'ArrowLeft',
		dirRight: 'ArrowRight',
		fn0: '',
		fn1: '',
		fn2: '',
		fn3: '',
		fn4: '',
		fn5: '',
		fn6: '',
		fn7: '',
		fn8: '',
		fn9: ''
	};

	const LABELS = {
		de: {
			globalMute: 'Global Mute (Alle Loks stumm)',
			boosterToggle: 'Gleisspannung Ein / Aus',
			stopAll: 'Nothalt (Alle Loks stoppen)',
			speedUp: 'Geschwindigkeit +',
			speedDown: 'Geschwindigkeit −',
			speedFastUp: 'Geschwindigkeit ++',
			speedFastDown: 'Geschwindigkeit −−',
			speedStop: 'Lok Halt (0)',
			dirLeft: 'Richtung Links / Zurück',
			dirRight: 'Richtung Rechts / Vorwärts',
			fnPrefix: 'Funktion F',
			pressKey: 'Taste drücken…',
			unset: '—',
			reset: 'Standard wiederherstellen',
			hint: 'Klicke auf eine Taste und drücke die gewünschte Tastenkombination (Esc bricht ab).'
		},
		en: {
			globalMute: 'Global Mute (Mute all locos)',
			boosterToggle: 'Track power On / Off',
			stopAll: 'Emergency stop (All locos)',
			speedUp: 'Speed +',
			speedDown: 'Speed −',
			speedFastUp: 'Speed ++',
			speedFastDown: 'Speed −−',
			speedStop: 'Loco Stop (0)',
			dirLeft: 'Direction Left / Reverse',
			dirRight: 'Direction Right / Forward',
			fnPrefix: 'Function F',
			pressKey: 'Press a key…',
			unset: '—',
			reset: 'Reset to defaults',
			hint: 'Click a key button and press the desired key (Esc cancels).'
		},
		es: {
			globalMute: 'Silencio global (Todas las locos)',
			boosterToggle: 'Tensión vía On / Off',
			stopAll: 'Parada de emergencia',
			speedUp: 'Velocidad +',
			speedDown: 'Velocidad −',
			speedFastUp: 'Velocidad ++',
			speedFastDown: 'Velocidad −−',
			speedStop: 'Parar loco (0)',
			dirLeft: 'Dirección Izquierda / Atrás',
			dirRight: 'Dirección Derecha / Adelante',
			fnPrefix: 'Función F',
			pressKey: 'Pulsa una tecla…',
			unset: '—',
			reset: 'Restaurar valores por defecto',
			hint: 'Haz clic en un botón y pulsa la tecla deseada (Esc cancela).'
		}
	};

	const ACTIONS = [
		'globalMute', 'boosterToggle', 'stopAll',
		'speedUp', 'speedDown', 'speedFastUp', 'speedFastDown', 'speedStop',
		'dirLeft', 'dirRight',
		'fn0', 'fn1', 'fn2', 'fn3', 'fn4', 'fn5', 'fn6', 'fn7', 'fn8', 'fn9'
	];

	let capturingAction = null;

	function normalizeKey(key)
	{
		if (!key) return '';
		if (key.length === 1 && key !== ' ') return key.toLowerCase();
		return key;
	}

	function getBindings()
	{
		const out = Object.assign({}, DEFAULTS);
		try
		{
			const raw = localStorage.getItem(STORAGE_KEY);
			if (raw)
			{
				const parsed = JSON.parse(raw);
				if (parsed && typeof parsed === 'object')
				{
					ACTIONS.forEach(function (a) {
						if (typeof parsed[a] === 'string') out[a] = normalizeKey(parsed[a]);
					});
				}
			}
		}
		catch (e) { /* ignore */ }
		return out;
	}

	function saveBindings(map)
	{
		try { localStorage.setItem(STORAGE_KEY, JSON.stringify(map)); } catch (e) { /* ignore */ }
	}

	function setBinding(action, key)
	{
		const map = getBindings();
		const norm = normalizeKey(key);
		if (norm)
		{
			ACTIONS.forEach(function (a) {
				if (a !== action && map[a] === norm) map[a] = '';
			});
		}
		map[action] = norm;
		saveBindings(map);
	}

	function resetBindings()
	{
		saveBindings(Object.assign({}, DEFAULTS));
	}

	function formatKey(key, lang)
	{
		if (!key) return (LABELS[lang] || LABELS.en).unset;
		if (key === ' ') return lang === 'de' ? 'Leertaste' : (lang === 'es' ? 'Espacio' : 'Space');
		if (key === 'ArrowUp') return '↑';
		if (key === 'ArrowDown') return '↓';
		if (key === 'ArrowLeft') return '←';
		if (key === 'ArrowRight') return '→';
		if (key === 'PageUp') return 'PgUp';
		if (key === 'PageDown') return 'PgDn';
		if (key.length === 1) return key.toUpperCase();
		return key;
	}

	function detectLang(explicitLang)
	{
		if (explicitLang && LABELS[explicitLang]) return explicitLang;
		const nav = (document.documentElement.lang || navigator.language || 'en').toLowerCase();
		if (nav.indexOf('de') === 0) return 'de';
		if (nav.indexOf('es') === 0) return 'es';
		return 'en';
	}

	function actionLabel(action, lang)
	{
		const dict = LABELS[lang] || LABELS.en;
		if (action.indexOf('fn') === 0) return dict.fnPrefix + action.substring(2);
		return dict[action] || action;
	}

	function matchAction(event)
	{
		if (!event || event.ctrlKey || event.altKey || event.metaKey) return null;
		const key = normalizeKey(event.key);
		if (!key) return null;
		const map = getBindings();
		for (let i = 0; i < ACTIONS.length; ++i)
		{
			const a = ACTIONS[i];
			if (map[a] && map[a] === key) return a;
		}
		return null;
	}

	function renderEditor(container, opts)
	{
		if (!container) return;
		const options = opts || {};
		const theme = options.theme || 'legacy';
		const lang = detectLang(options.lang);
		const dict = LABELS[lang] || LABELS.en;
		const map = getBindings();
		const isModern = theme === 'modern';

		container.innerHTML = '';

		const hint = document.createElement('p');
		hint.textContent = dict.hint;
		hint.style.fontSize = '12px';
		hint.style.margin = '0 0 10px 0';
		hint.style.opacity = '0.8';
		container.appendChild(hint);

		const list = document.createElement('div');
		list.className = isModern ? 'rc-km-list' : 'rc-km-legacy-list';
		if (!isModern)
		{
			list.style.maxHeight = '320px';
			list.style.overflowY = 'auto';
			list.style.border = '1px solid #888';
			list.style.borderRadius = '4px';
			list.style.padding = '4px 8px';
		}

		ACTIONS.forEach(function (action) {
			const row = document.createElement('div');
			row.className = isModern ? 'rc-km-row' : 'rc-km-legacy-row';
			if (!isModern)
			{
				row.style.display = 'flex';
				row.style.alignItems = 'center';
				row.style.justifyContent = 'space-between';
				row.style.gap = '8px';
				row.style.padding = '4px 0';
				row.style.borderBottom = '1px solid rgba(128,128,128,0.25)';
			}

			const lbl = document.createElement('span');
			lbl.className = isModern ? 'rc-km-label' : '';
			lbl.textContent = actionLabel(action, lang);
			row.appendChild(lbl);

			const ctrl = document.createElement('div');
			ctrl.style.display = 'flex';
			ctrl.style.alignItems = 'center';
			ctrl.style.gap = '6px';

			const keyBtn = document.createElement('button');
			keyBtn.type = 'button';
			keyBtn.className = isModern ? 'rc-km-keybtn' : 'text_button';
			keyBtn.textContent = capturingAction === action ? dict.pressKey : formatKey(map[action], lang);
			if (!isModern)
			{
				keyBtn.style.minWidth = '96px';
				keyBtn.style.padding = '3px 8px';
			}
			if (capturingAction === action)
			{
				keyBtn.classList.add('recording');
			}
			keyBtn.addEventListener('click', function (ev) {
				ev.preventDefault();
				ev.stopPropagation();
				capturingAction = action;
				renderEditor(container, options);
				const onKey = function (kev) {
					kev.preventDefault();
					kev.stopPropagation();
					window.removeEventListener('keydown', onKey, true);
					const k = kev.key;
					capturingAction = null;
					if (k !== 'Escape' && k !== 'Shift' && k !== 'Control' && k !== 'Alt' && k !== 'Meta')
					{
						setBinding(action, k);
					}
					renderEditor(container, options);
				};
				window.addEventListener('keydown', onKey, true);
			});
			ctrl.appendChild(keyBtn);

			if (map[action])
			{
				const clearBtn = document.createElement('button');
				clearBtn.type = 'button';
				clearBtn.className = isModern ? 'rc-km-clearbtn' : 'text_button';
				clearBtn.textContent = '×';
				clearBtn.title = 'Clear';
				if (!isModern)
				{
					clearBtn.style.padding = '3px 7px';
				}
				clearBtn.addEventListener('click', function (ev) {
					ev.preventDefault();
					ev.stopPropagation();
					setBinding(action, '');
					renderEditor(container, options);
				});
				ctrl.appendChild(clearBtn);
			}

			row.appendChild(ctrl);
			list.appendChild(row);
		});

		container.appendChild(list);

		const footer = document.createElement('div');
		footer.style.marginTop = '10px';
		footer.style.display = 'flex';
		footer.style.justifyContent = 'flex-end';

		const resetBtn = document.createElement('button');
		resetBtn.type = 'button';
		resetBtn.className = isModern ? 'rc-cv-btn' : 'text_button';
		resetBtn.textContent = dict.reset;
		resetBtn.addEventListener('click', function (ev) {
			ev.preventDefault();
			ev.stopPropagation();
			capturingAction = null;
			resetBindings();
			renderEditor(container, options);
		});
		footer.appendChild(resetBtn);
		container.appendChild(footer);
	}

	window.rcKeymap = {
		getBindings: getBindings,
		setBinding: setBinding,
		resetBindings: resetBindings,
		formatKey: formatKey,
		matchAction: matchAction,
		isCapturing: function () { return capturingAction !== null; },
		renderEditor: renderEditor
	};
})();

function fireRequestAndForget(url)
{
	var xmlHttp = new XMLHttpRequest();
	xmlHttp.open('GET', url, true);
	xmlHttp.send(null);
}

function checkAvailability()
{
	var xmlHttp = new XMLHttpRequest();
	xmlHttp.onerror = function()
	{
		setTimeout(function() { checkAvailability(); }, 3000);
	}
	xmlHttp.onload = function()
	{
		location.reload();
	}
	xmlHttp.open('GET', '/', true);
	xmlHttp.send(null);
}

function updateLocoControls()
{
	var layout = document.getElementById('layout');
	if (!layout)
	{
		return;
	}
	var layerSelector = document.getElementById('layer_selector');
	if (!layerSelector)
	{
		return;
	}

	maxNumberOfLocoControlsInScreen = Math.floor(document.documentElement.clientWidth / 252);
	if (numberOfLocoControls > maxNumberOfLocoControlsInScreen)
	{
		numberOfLocoControls = maxNumberOfLocoControlsInScreen;
	}

	var left = numberOfLocoControls * 252;
	left += "px";
	layout.style.left = left;
	layerSelector.style.left = left;

	for (var control = 0; control <= MaxNumberOfLocoControls; ++control)
	{
		var element = document.getElementById('loco_container_' + control);
		if (!element)
		{
			continue;
		}
		if (control > numberOfLocoControls)
		{
			element.classList.add('hidden');
		}
		else
		{
			element.classList.remove('hidden');
		}
	}

	var reduce = document.getElementById("reduce_locos");
	if (reduce)
	{
		if (numberOfLocoControls == 0)
		{
			reduce.classList.add("hidden");
		}
		else
		{
			reduce.classList.remove("hidden");
			if (numberOfLocoControls >= maxNumberOfLocoControlsInScreen || numberOfLocoControls >= MaxNumberOfLocoControls)
			{
				reduce.style.left = (numberOfLocoControls * 252 - 30) + "px";
				reduce.style.width = "30px";
			}
			else
			{
				reduce.style.left = (numberOfLocoControls * 252 - 15) + "px";
				reduce.style.width = "15px";
			}
		}
	}

	var extend = document.getElementById("extend_locos");
	if (extend)
	{
		if (numberOfLocoControls >= maxNumberOfLocoControlsInScreen || numberOfLocoControls >= MaxNumberOfLocoControls)
		{
			extend.classList.add("hidden");
		}
		else
		{
			extend.classList.remove("hidden");
			extend.style.left = (numberOfLocoControls * 252) + "px";
			if (numberOfLocoControls > 0)
			{
				extend.style.width = "15px";
			}
			else
			{
				extend.style.width = "30px";
			}
		}
	}
}

function reduceLocos()
{
	if (numberOfLocoControls == 0)
	{
		return;
	}
	--numberOfLocoControls;
	updateLocoControls();
}

function extendLocos()
{
	if (numberOfLocoControls >= maxNumberOfLocoControlsInScreen)
	{
		return;
	}
	++numberOfLocoControls;
	updateLocoControls();
}

function swapRelations(atlock, ownPriority, up)
{
	var ownElementName = 's_relation_' + atlock + '_' + ownPriority + '_';
	var ownElementType = document.getElementById(ownElementName + 'type');
	var ownElementId = document.getElementById(ownElementName + 'id');
	var ownElementState = document.getElementById(ownElementName + 'state');
	if (!ownElementType)
	{
		alert("Own element does not exist: " + ownElementName);
		return;
	}
	var ownType = ownElementType.value;
	var ownId = 0;
	if (ownElementId)
	{
		ownId = ownElementId.value;
	}
	var ownState = 0;
	if (ownElementState)
	{
		ownState = ownElementState.value;
	}

	var otherPriority = ownPriority;
	var otherElementName;
	var otherElementType = false;
	while (!otherElementType)
	{
		if (up == 'up')
		{
			--otherPriority;
			if (otherPriority == 0)
			{
				return;
			}
		}
		else
		{
			++otherPriority;
			if (otherPriority == 255)
			{
				return;
			}
		}
		otherElementName = 's_relation_' + atlock + '_' + otherPriority + '_';
		otherElementType = document.getElementById(otherElementName + 'type');
	}
	var otherElementId = document.getElementById(otherElementName + 'id');
	var otherElementState = document.getElementById(otherElementName + 'state');

	var otherType = otherElementType.value;

	var otherId = 0;
	if (otherElementId)
	{
		otherId = otherElementId.value;
	}
	var otherState = 0;
	if (otherElementState)
	{
		otherState = otherElementState.value;
	}

	loadRelationObject(atlock, ownPriority, otherType, otherId, otherState);
	loadRelationObject(atlock, otherPriority, ownType, ownId, ownState);
}

function enableNoSleep()
{
	document.removeEventListener('click', enableNoSleep, false);
	noSleep.enable();
}

window.layoutPosX = 0;
window.layoutPosY = 0;

var numberOfLocoControls = 1;
var maxNumberOfLocoControlsInScreen = Math.floor(document.documentElement.clientWidth / 252);
const MaxNumberOfLocoControls = 5;

var noSleep = new NoSleep();
document.addEventListener('click', enableNoSleep, false);

var updater = new EventSource('/?cmd=updater');
updater.addEventListener('message', dataUpdate);

updater.addEventListener('error', dataUpdateError);

window.addEventListener('resize', updateLocoControls);

